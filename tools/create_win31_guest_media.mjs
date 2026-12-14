#!/usr/bin/env node

/*
 * Build a reproducible FAT16 guest disk for standalone SoftPC testing.
 *
 * The supplied DOS 5 hard-disk image is a useful boot template but also
 * contains an old Windows installation. This tool retains only its three
 * DOS boot files, then installs the supplied Windows 3.1 distribution in
 * C:\EWIN31. An optional DOS companion image supplies guest-only boot
 * configuration such as HIMEM.SYS. It never changes either source image and
 * refuses to overwrite an existing output image.
 */

import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';

function fail(message) { throw new Error(`create_win31_guest_media: ${message}`); }
function usage() { fail('usage: node tools/create_win31_guest_media.mjs <dos-template.img> <new-output.img> <win31-source-dir> [dos-companion.img] [--guest-himem] [--guest-emm386]'); }

const args = process.argv.slice(2);
let guestHimem = false;
let guestEmm386 = false;
while (args.at(-1) === '--guest-himem' || args.at(-1) === '--guest-emm386') {
    const flag = args.pop();
    if (flag === '--guest-himem') guestHimem = true;
    else guestEmm386 = true;
}
if (guestEmm386) guestHimem = true;
const [templatePath, outputPath, sourcePath, companionPath] = args;
if (!templatePath || !outputPath || !sourcePath || args.length < 3 || args.length > 4) usage();
if (guestEmm386 && !companionPath)
    fail('--guest-emm386 requires a DOS companion supplying HIMEM.SYS');
if (fs.existsSync(outputPath)) fail(`refusing to overwrite ${outputPath}`);

const image = fs.readFileSync(templatePath);
const sourceEntries = fs.readdirSync(sourcePath, { withFileTypes: true })
    .filter((entry) => entry.isFile())
    .map((entry) => ({ name: entry.name.toUpperCase(), data: fs.readFileSync(path.join(sourcePath, entry.name)) }))
    .sort((left, right) => left.name.localeCompare(right.name));

function shortName(name) {
    if (name === '.') return Buffer.from('.          ', 'ascii');
    if (name === '..') return Buffer.from('..         ', 'ascii');
    if (!/^[A-Z0-9!#$%&'()@^_`{}~.-]+$/.test(name)) fail(`not an 8.3 DOS file name: ${name}`);
    const split = name.split('.');
    if (split.length > 2 || split[0].length === 0 || split[0].length > 8 ||
        (split.length === 2 && (split[1].length === 0 || split[1].length > 3))) fail(`not an 8.3 DOS file name: ${name}`);
    return Buffer.from(split[0].padEnd(8, ' ') + (split.length === 2 ? split[1] : '').padEnd(3, ' '), 'ascii');
}
for (const entry of sourceEntries) shortName(entry.name);

function expandSzdd(input) {
    const signature = Buffer.from([0x53, 0x5a, 0x44, 0x44, 0x88, 0xf0, 0x27, 0x33, 0x41]);
    if (!input.subarray(0, signature.length).equals(signature))
        fail('expected SZDD-compressed Windows 3.1 file');
    const length = input.readUInt32LE(10);
    const output = Buffer.alloc(length);
    const window = Buffer.alloc(4096, 0x20);
    let source = 14, target = 0, ring = 0xfee, flags = 0, remaining = 0;
    while (target < length) {
        if (remaining === 0) { flags = input[source++]; remaining = 8; }
        if ((flags & 1) !== 0) {
            const value = input[source++];
            output[target++] = value; window[ring] = value; ring = (ring + 1) & 0xfff;
        } else {
            let position = input[source++] | ((input[source++] & 0xf0) << 4);
            let count = (input[source - 1] & 0x0f) + 3;
            while (count-- !== 0 && target < length) {
                const value = window[position++ & 0xfff];
                output[target++] = value; window[ring] = value; ring = (ring + 1) & 0xfff;
            }
        }
        flags >>>= 1; --remaining;
    }
    return output;
}

function volume(bytes, companionPath) {
    const boot = companionPath && bytes.readUInt16LE(11) === 512 ? 0 : bytes.readUInt32LE(0x1be + 8) * 512;
    const sector = bytes.readUInt16LE(boot + 11);
    const sectors = bytes[boot + 13];
    const reserved = bytes.readUInt16LE(boot + 14);
    const fatCount = bytes[boot + 16];
    const rootEntryCount = bytes.readUInt16LE(boot + 17);
    const total = bytes.readUInt16LE(boot + 19) || bytes.readUInt32LE(boot + 32);
    const fatSectors = bytes.readUInt16LE(boot + 22);
    if (sector !== 512 || !sectors || !fatCount || !rootEntryCount || !fatSectors || (!companionPath && !total))
        fail(companionPath ? 'DOS companion is not the expected FAT image: ' + companionPath :
            'template is not the expected FAT16 hard-disk layout');
    const fatOffset = boot + reserved * sector;
    const fatBytes = fatSectors * sector;
    const rootOffset = fatOffset + fatCount * fatBytes;
    const rootSectors = Math.ceil(rootEntryCount * 32 / sector);
    const dataOffset = rootOffset + rootSectors * sector;
    const clusterBytes = sectors * sector;
    const clusterCount = Math.floor((total - reserved - fatCount * fatSectors - rootSectors) / sectors);
    const fat12 = companionPath && clusterCount < 4085;
    const limit = companionPath ? 65535 : clusterCount;
    const maxCluster = companionPath ? 0xffff : clusterCount + 1;

    function next(cluster) {
        if (!fat12) return bytes.readUInt16LE(fatOffset + cluster * 2);
        const pair = bytes.readUInt16LE(fatOffset + Math.floor(cluster * 3 / 2));
        return (cluster & 1) === 0 ? pair & 0x0fff : pair >>> 4;
    }
    function clusterOffset(cluster) {
        return dataOffset + (cluster - 2) * clusterBytes;
    }
    function read(name) {
        const wanted = shortName(name);
        for (let index = 0; index < rootEntryCount; ++index) {
            const offset = rootOffset + index * 32;
            if (!bytes[offset]) break;
            if (bytes[offset] === 0xe5 || bytes[offset + 11] === 0x0f) continue;
            if (!bytes.subarray(offset, offset + 11).equals(wanted)) continue;
            const chunks = [];
            let cluster = bytes.readUInt16LE(offset + 26);
            let remaining = bytes.readUInt32LE(offset + 28);
            while (remaining > 0) {
                if (cluster < 2 || cluster > maxCluster || chunks.length > limit)
                    fail(companionPath ? 'invalid FAT chain for DOS companion ' + name : 'invalid FAT chain in DOS template');
                const start = clusterOffset(cluster);
                const amount = Math.min(remaining, clusterBytes);
                chunks.push(bytes.subarray(start, start + amount));
                remaining -= amount;
                cluster = next(cluster);
            }
            return { name, attr: bytes[offset + 11], data: Buffer.concat(chunks) };
        }
        fail(companionPath ? 'DOS companion file ' + name + ' is absent' :
            'DOS boot file ' + name + ' is absent from the template');
    }
    return { read, next, clusterOffset, clusterBytes, clusterCount, fatCount, fatBytes,
        fatOffset, rootOffset, rootEntryCount };
}

const disk = volume(image);
const { fatOffset, rootOffset, rootEntryCount, fatCount, fatBytes, clusterCount, clusterBytes } = disk;
const maxCluster = clusterCount + 1;
const files = ['IO.SYS', 'MSDOS.SYS', 'COMMAND.COM'].map(disk.read);

/* Rebuild the file allocation layer while retaining the template's MBR,
 * partition table and DOS boot sector. */
image.fill(0, fatOffset, rootOffset + rootEntryCount * 32);
function setFat(cluster, value) {
    for (let copy = 0; copy < fatCount; ++copy) image.writeUInt16LE(value, fatOffset + copy * fatBytes + cluster * 2);
}
setFat(0, 0xfff8);
setFat(1, 0xffff);
let nextCluster = 2;
function allocate(count) {
    if (count === 0) return 0;
    if (nextCluster + count - 1 > maxCluster) fail('guest source does not fit in the FAT16 template');
    const first = nextCluster;
    for (let index = 0; index < count; ++index) setFat(nextCluster + index, index + 1 < count ? nextCluster + index + 1 : 0xffff);
    nextCluster += count;
    return first;
}
function writeClusters(firstCluster, data) {
    let cluster = firstCluster;
    let inputOffset = 0;
    while (inputOffset < data.length) {
        if (cluster < 2 || cluster > maxCluster) fail('invalid cluster ' + cluster);
        const destination = disk.clusterOffset(cluster);
        image.fill(0, destination, destination + clusterBytes);
        const amount = Math.min(clusterBytes, data.length - inputOffset);
        data.copy(image, destination, inputOffset, inputOffset + amount);
        inputOffset += amount;
        cluster = disk.next(cluster);
    }
}
function writeDirectoryEntry(destination, name, attr, firstCluster, size) {
    destination.fill(0);
    shortName(name).copy(destination, 0);
    destination[11] = attr;
    destination.writeUInt16LE(firstCluster, 26);
    destination.writeUInt32LE(size, 28);
}

function storeFile(data) {
    const firstCluster = allocate(Math.ceil(data.length / clusterBytes));
    writeClusters(firstCluster, data);
    return firstCluster;
}

if (guestHimem && !companionPath) {
    /* HIMEM remains a guest DOS driver.  This merely stages the original
       Windows 3.1 distribution file and a guest CONFIG.SYS; it neither links
       nor implements XMS in the standalone VM host. */
    const packed = fs.readFileSync(path.join(sourcePath, 'HIMEM.SY_'));
    const himem = { name: 'HIMEM.SYS', attr: 0x20, data: expandSzdd(packed) };
    const config = { name: 'CONFIG.SYS', attr: 0x20,
        data: Buffer.from('DEVICE=HIMEM.SYS\r\nFILES=30\r\n', 'ascii') };
    const autoexec = { name: 'AUTOEXEC.BAT', attr: 0x20,
        data: Buffer.from('', 'ascii') };
    files.push(himem, config, autoexec);
}
if (companionPath) {
    const companion = volume(fs.readFileSync(companionPath), companionPath);
    for (const name of ['HIMEM.SYS', 'CONFIG.SYS', 'AUTOEXEC.BAT']) {
        const companionFile = companion.read(name);
        if (guestEmm386 && name === 'CONFIG.SYS') {
            companionFile.data = Buffer.from(
                'DEVICE=HIMEM.SYS\r\nDEVICE=EMM386.EXE RAM\r\nDOS=HIGH,UMB\r\nFILES=30\r\n',
                'ascii');
        }
        files.push(companionFile);
    }
}
if (guestEmm386) {
    const packed = fs.readFileSync(path.join(sourcePath, 'EMM386.EX_'));
    const data = expandSzdd(packed);
    files.push({ name: 'EMM386.EXE', attr: 0x20, data });
}
for (const file of files) file.firstCluster = storeFile(file.data);
const directoryEntries = 2 + sourceEntries.length;
const sourceDirectoryCluster = allocate(Math.ceil(directoryEntries * 32 / clusterBytes));
const directoryData = Buffer.alloc(Math.ceil(directoryEntries * 32 / clusterBytes) * clusterBytes);
writeDirectoryEntry(directoryData.subarray(0, 32), '.', 0x10, sourceDirectoryCluster, 0);
writeDirectoryEntry(directoryData.subarray(32, 64), '..', 0x10, 0, 0);
for (let index = 0; index < sourceEntries.length; ++index) {
    const source = sourceEntries[index];
    const firstCluster = storeFile(source.data);
    writeDirectoryEntry(directoryData.subarray((index + 2) * 32, (index + 3) * 32), source.name, 0x20, firstCluster, source.data.length);
}
writeClusters(sourceDirectoryCluster, directoryData);
for (let index = 0; index < files.length; ++index) {
    const file = files[index];
    writeDirectoryEntry(image.subarray(rootOffset + index * 32, rootOffset + (index + 1) * 32), file.name, file.attr, file.firstCluster, file.data.length);
}
writeDirectoryEntry(image.subarray(rootOffset + files.length * 32, rootOffset + (files.length + 1) * 32), 'EWIN31', 0x10, sourceDirectoryCluster, 0);

fs.writeFileSync(outputPath, image, { flag: 'wx' });
console.log(`created ${outputPath}`);
console.log(`files=${sourceEntries.length} allocated_clusters=${nextCluster - 2}/${clusterCount} sha256=${crypto.createHash('sha256').update(image).digest('hex')}`);
