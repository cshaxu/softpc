# MVDM / OpenNT 当前差异账本

T92 S6 基准切换说明：本文件保留各历史时点的 OpenNT 差异与修复沿革，
不再充当当前镜像验收基准。当前基准为固定 XP SP1 的必要源码子集；见
[当前身份清单](xp-sp1-current-manifest.tsv) 与
[T92 子集及本地补丁记录](../../../history/M9-T92-xp-sp1-softpc-mirror-rebase-proposal.md)。
以下历史数字和语义说明不回写成新的 XP 统计。

T100 S1 P132 compacts vga_mode.c's existing packed-scanout predicate and
restores original comment text. Supported EXEs are unchanged except build
metadata. Selected fixed-XP diff falls from +9/-3 to +3/-3; the three retained
conditions and independent restoration evidence are R0539-R0541 in the
[T100 audit](m9-t100-progress.md). Historical entries below are unchanged.

T100 S1 P130 narrows the existing v7_video.c preserve-memory validation
repair to the V7 predicate argument. Original assignment order and surrounding
text are restored; fixed-XP selected difference changes from +3/-3 to +1/-1.
The T70 entry below remains historical. Current evidence and owner decision
R0537 belong to the [T100 audit](m9-t100-progress.md).

### T99 S24 第五层排除分支

`base/video/ega_read.c` 的 `EGA_DUMP || EGA_STAT` 调试分支在当前
双架构编译上下文中不选中，其体替换为 `#error`，保留原条件及
OpenNT 行号边界；这是镜像条件治理，不改变选中路径。

### T99 S30 原条件的 XP 行号映射（P7 验证）

在重复条件父级与实际上下文对照中，六个既有 `#line` 仍指向旧行号，
且恰好落在 XP 中其他同名条件的位置；逐处按固定 XP 原条件边界修正：
`mouse_io.c` 4735→4938、`at_dma.c` 351→417、`ega_prts.c`
2617→2667 与 2760→2824、`vga_mode.c` 386→439、`vga_vide.c`
432→451。条件和分支体未改变。另一处 `gvi.h` 的 `#line 645` 已
正确指向 XP 第 644 行条件结束后的第 645 行，不修改。另对上述五文件中的四个核对并修正 65 处条件邻接行号；又在
`gfx_updt.c`、`vga_prts.c`、`ega_vide.c`、`keyba.c`、`printer.c`
核对修正 145 处，合计 10 文件 216 处。[逐位置清单](m9-t99-s30-p7-line-mapping.tsv) 留存原／新数值及 XP 相邻源码证据。
十个编译单元的 x86/x64 实际命令选中预处理输出逐字节一致；双架构
构建、发布和各架构 186 项后台及 8 项原生测试全部通过。

### T99 S30 XP 行号映射 P8（批次验证）

`video.c`、`com.c`、`ega_read.c`、`fdisk.c`、`timer.c`、`ega_writ.c`、
`egawrtm0.c`、`v7_ports.c`、`rom.c`、`v7_video.c` 共修正 89 处
诊断行号；固定 XP 中对应条件边界和下一源码行一致。逐位置清单见
[P8 映射](m9-t99-s30-p8-line-mapping.tsv)。x86/x64 十个实际
编译单元的选中预处理输出逐字节一致。双架构构建和各架构 186 项后台、
8 项原生测试全部通过。

### T99 S30 XP 行号映射 P9（批次验证）

十个镜像 C 文件共修正 25 处诊断行号；逐位置清单见
[P9 映射](m9-t99-s30-p9-line-mapping.tsv)。两架构预处理结果逐字节
一致，双架构构建及各架构 186 项后台、8 项原生测试全部通过。

### T99 S30 XP 行号映射 P10（批次验证）

六个镜像 C 文件及四个头文件共修正 10 处诊断行号；清单见
[P10 映射](m9-t99-s30-p10-line-mapping.tsv)。两架构实际编译单元与头文件包含上下文预处理结果一致，
双架构构建及各架构 186 项后台和 8 项原生测试通过。

### T99 S30 XP 行号映射 P11（批次验证）

`base/inc/sas.h` 四处诊断行号根据 XP 相邻条件和源码修正，
见 [P11 映射](m9-t99-s30-p11-line-mapping.tsv)。选取四个实际
包含该头的编译单元，各架构预处理输出一致；双架构构建及各架构
186 项后台与 8 项原生测试均通过。

### T99 S30 XP 行号映射 P12（批次验证）

人工核对根条件边界时，在 `gvi.h`、`time_day.c`、`timer.c` 发现
7 处旧诊断行号；同时登记 `gfx_updt.c` 中 XP 5967 的未使用
NT Console stream 声明被排除，关联宿主实现按 S20 已排除。原值、XP 位置和邻接源码见
[P12 映射](m9-t99-s30-p12-line-mapping.tsv)。双架构预处理
对照一致，构建及各架构 186 项后台、8 项原生测试均通过。

### T99 S30 XP 行号映射 P13（批次验证）

扩展扫描的首批在十个镜像文件修正 603 个候选诊断行号；
逐位置证据见 [P13 映射](m9-t99-s30-p13-line-mapping.tsv)。
另有 63 个前缀或行距不一致候选仍待单独核查。两架构预处理
对照、构建和各 186 项后台、8 项原生测试通过。x64 原生组前两次
在 compact Console 子进程初始化失败，单项及后续两次整组通过；
原因未确定，完整记录见独立审查。

### T99 S30 XP 行号映射 P14（批次验证）

十个镜像 C 文件修正 135 处完整前缀匹配的诊断行号；逐位置见
[P14 映射](m9-t99-s30-p14-line-mapping.tsv)。双架构构建、预处理对照
及各 186 后台、8 原生测试通过。x86 原生首次 compact Console 子进程
初始化失败，完整原生组重跑通过，原因尚不明确。

### T99 S30 XP 行号映射 P15（批次验证）

十个镜像 C 文件修正 59 处完整前缀匹配的诊断行号；逐位置见
[P15 映射](m9-t99-s30-p15-line-mapping.tsv)。双架构预处理结果一致，
构建及各 186 项后台、8 项原生测试通过。

### T99 S30 XP 行号映射 P16（批次验证）

十个镜像 C 文件修正 34 处完整前缀匹配的诊断行号；逐位置见
[P16 映射](m9-t99-s30-p16-line-mapping.tsv)。双架构预处理结果一致，
构建及各 186 项后台、8 项原生测试通过。

### T99 S30 XP 行号映射 P17（批次验证）

七个头文件和三个镜像 C 文件修正 16 处诊断行号；逐位置见
[P17 映射](m9-t99-s30-p17-line-mapping.tsv)。实际头文件消费者及
双架构预处理对照、构建及各架构 186 后台、8 原生测试通过；
x64 原生组首轮 compact Console 子进程初始化失败，整组复跑通过，
原因尚不明确。

### T99 S30 XP 行号映射 P18（批次验证）

十个镜像文件共修正 12 处诊断行号；有行距差异时依据实际对应的
XP 源码锚点，而不是机械采用条件边界后的行号。逐位置见
[P18 映射](m9-t99-s30-p18-line-mapping.tsv)。两架构实际预处理一致，
构建及各 186 项后台、8 项原生测试通过。

### T99 S30 XP 行号映射 P19（批次验证）

六个镜像 C 文件修正七处行号，涵盖相邻 line 指令及源码偏移差异；
逐位置见 [P19 映射](m9-t99-s30-p19-line-mapping.tsv)。双架构预处理结果一致，
构建及各 186 项后台、8 项原生测试均通过。

### T99 S30 XP 行号映射 P24（批次验证）

配对分支审查中发现软盘和视频路径四处旧诊断行号；逐位置见
[P24 映射](m9-t99-s30-p24-line-mapping.tsv)。两架构预处理输出一致，
构建及各 186 项后台、8 项原生测试通过。

### T99 S30 host CCPU 条件结构 P25（批次验证）

删除 `host/inc/host_cpu.h` 中 XP 没有的新增 else/error 两行，保留
CCPU 专有声明。两架构实际消费者均经 `cpu4.h` 的既有非 CCPU
错误保护；隔离实际参数探针验证选中输出一致和强制非 CCPU 拒绝。
双架构构建及各 186 项后台、8 项原生测试均通过。

### T99 S30 CCPU host 声明条件统一（批次验证）

`host/inc/host_cpu.h` 原 XP 通用写入函数声明无 `#ifdef CCPU`，
紧随其后的 CCPU 专有声明已有原始 `#ifdef CCPU`。本地此前在前一组
声明另包一层同条件并在 else 报错。保留全部本地 ABI 类型声明，移除
额外外层框架，把必要的 `!CCPU` 错误放进后一个原始框架的新增 else。
P25 重新核对后移除了该新增 else：原始条件结构已恢复；实际所有
构建消费者均通过 `cpu4.h` 的既有非 CCPU 错误保持边界。`#line` 从不正确的 442 修正为 XP 原条件起始行 419。
双架构 GCC 对支持配置的头文件预处理输出逐字节相同，禁用 CCPU 时
修正前后均报错；批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 EGA 结构前置声明条件（批次验证）

`base/inc/egacpu.h` 的本地 `struct VGAGLOBALSETTINGS;` 前置声明用于
现有 C-VID 类型身份，是声明而非运行时行为。移除仅包围该声明、
XP 无对应框架的本地 `#ifdef C_VID`，保留声明和后续字段的条件／
错误检查。用与真实调用者一致的命令覆盖 x86、x64 共 50 个包含
上下文，候选前后预处理输出逐字节相同；先前独立 50 上下文检查
表明禁用 C_VID 的实际配置仍由其他检查拒绝。非 C-VID 宏状态会多
看到一个不完整结构标签，不能宣称该文本接口在任意假想调用者中
完全不变；本地前置声明及 ABI 字段仍登记为必要差异。批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 CHAIN2 标记重复条件合并（批次验证）

`base/video/gfx_updt.c` 既有 `#ifndef NEC_98` 分支中，CGA 标记设置
的 XP 原始 `CPU_40_STYLE` 条件已对非 CPU40 构建报错；后续本地
CHAIN2 修复周围重复了同一错误检查，期间未改变相关宏。移除本地
重复框架，保留原始条件、`#line` 和 T88 的 `SetMarkPointers(4)`
实际修复；该调用仍是镜像功能差异，未从登记中剔除。真实双架构
编译上下文前后预处理输出逐字节相同，局部禁用 CPU40 时前一原始
条件仍报错。批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 NT 图形宿主重复条件合并（批次验证）

`host/src/nt_graph.c` 的第一个顶层 `!SOFTPC_STANDALONE` 条件已
对不支持配置报错；此后直至末尾的受影响区域没有引入头文件或
重新定义此宏。移除三个重复的本地错误框架，并移除本地 V7 绘制
修复外层重复的 standalone 框架，保留 V7 条件本身、原 XP 的 NEC
兄弟条件、显示代码及既有 `#line`。XP 选中内容中被子集省略的
原 NT fullscreen guard 已保留例外说明，不增加其他绘制路径。
双架构真实编译命令的预处理选中输出逐字节一致；局部取消 standalone
后仍命中第一个保留错误。批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 Reset 重复错误检查合并（批次验证）

`base/bios/reset.c` 保留原始选中的 `#ifndef NTVDM` 外层，其内原 DOS
鼠标驱动实例的调用在 standalone 子集中已有明确遗漏说明。该处额外
本地 `#ifndef SOFTPC_STANDALONE/#error` 仅覆盖 `!NTVDM && !standalone`；
随后原 XP 的磁盘设备条件框架之排除分支已对同一组合报错。两处之间
未修改这些宏；NEC_98 配置还会由已有独立错误拒绝。移除额外内层
框架，保留原始条件、遗漏说明和 `#line`。双架构实际编译命令选中
预处理结果逐字节相同，局部强制无 NTVDM 且无 standalone 时仍命中
后续错误；批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 PPI 重复错误检查合并（批次验证）

`base/keymouse/ppi.c` 开头原始 `#ifndef NTVDM` 下的本地错误已拒绝
`!NTVDM && !SOFTPC_STANDALONE`，其后无同名宏修改。移除 ppi_outb
内重复的本地嵌套错误检查，保留原 XP `#ifndef NTVDM` 框架：其选中
旧扬声器内容已由现有 `HostPpiState` 接线替代，此子集遗漏是本地例外。
移除捕获中的重复检查，并将恢复中的对应 `#elif` 保留为独立的
`#if defined(SOFTPC_STANDALONE)`，继续只在 standalone 调用接线。
真实双架构命令的预处理输出不变；隔离模拟两种 NTVDM 宏组合亦前后
一致，二者均不定义时仍由开头保护报错。模拟不声称 NTVDM 产品可用；
批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 PIC 快照重复条件合并（批次验证）

`base/system/ica.c` 的本地 PIC 快照捕获先后要求
`CPU_40_STYLE && !NTVDM` 及 `HOOKED_IRETS`，不满足均明确报错。
恢复函数前没有改变这三个宏，故删除恢复函数中相同的两组重复框架，
保留保存／恢复代码和首组保护。双架构实际编译命令的预处理选中输出
逐字节相同；在首组位置分别禁用 CPU、启用 NTVDM、禁用 IRET hooks，
均触发相应原有错误。首组框架和快照代码依然是具体本地例外；本次
未改变快照格式及运行时行为，批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 C-VID 头文件重复条件合并（批次验证）

`base/inc/cpu_vid.h` 的 READ_POINTERS 定义已要求 `CPU_40_STYLE` 与
`C_VID` 同时成立，否则明确报错；在本文件其后的本地 glue 函数声明
前再次判断同一表达式，期间无宏定义变更。移除后一组冗余条件框架，
保留全部声明、第一组错误边界及后续行号。双架构编译器探针证明选中
输出相同，三种不满足条件的组合均由第一组报错。第一组是 C-VID ABI
的必要本地例外；批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 FPU endian 重复条件合并（批次验证）

`host/inc/cfpu_def.h` 六组相邻浮点布局上的本地 `LITTLEND` 判断中，
第一组已对非小端单独 `#error`，至其余五组之间没有改变该宏的代码。
因此移除后五组额外条件框架，保留第一组防护、小端布局和原有
`#line`；这五个结构的位置重新与 XP 的无条件结构一致。双架构实际
GCC 的头文件预处理选中输出逐字节一致，且未定义 `LITTLEND` 时
第一组仍报错。保留的第一组是必要的本地 endian 安全边界，与 XP
条件结构不同，明确作为本地例外；批次双架构构建和完整测试已完成，初次原生失败及重跑见独立报告。

### T99 S30 鼠标定时分支原始条件恢复（批次验证）

`base/keymouse/mouse.c` 的 `case 0x1`–`0x4` 对应 XP 第 393 行
`#ifndef PROD`，原条件体内的诊断随旧中断突发实现一起移除，但原有
条件框架此前漏掉。保留现有计时器逻辑，在对应 case 内补回条件和
单一 `#error`；原 XP 中后续 `break` 为第 406 行，故使用 `#line 406`。
双架构实际编译命令均定义 `PROD`，候选前后预处理选中输出逐字节
相同。诊断原本嵌于已删除的旧中断 if，条件框架位置相对该已删除的
运行时 if 无法保持；不恢复旧逻辑。批次双架构构建和完整测试已完成，
初次原生失败及重跑见独立报告。

### T99 S30 XP 声卡宿主线程内条件的位置例外

`host/src/nt_sbdsp.c` 的 XP 第 2793 行 `#if 0` 位于
`DspThreadEntry` 内。该原生宿主 DMA 工作线程已由 T93 音频接线
从本地实现中移除；当前第 1508 行保留该禁用分支的单一 `#error`
框架，位置位于 `ContinueDMA` 之后，而不是不存在的原函数体内。
`#line 2810` 保留原分支后的诊断行号。不能仅为使物理位置一致而
恢复不再使用的宿主工作线程，也不把这项位置差异当作行为修复。
与该条件框架相应的 XP 排除内容继续计入既有子集来源，不隐藏本地
线程实现差异；T20 第 1 层记录已有该禁用分支的来源和处理。

### T99 S30 冗余 C_VID 条件分支

`base/inc/egacpu.h` 保留 XP 原有 `C_VID` 条件框架，移除额外的
`#else/#error`。覆盖双架构 50 个实际消费者的预处理探针显示，强制
关闭 C_VID 时它们仍由其他明确的 `#error` 拒绝；该结论不扩大到未来
可能出现的调用者。

### T99 S30 冗余 NEC_98 条件分支

`mouse_io.c`、`ppi.c`、`video.c` 共五处原 XP 没有 `#else` 的
`#ifndef NEC_98` 结构移除后加的重复 `#else/#error`，保留原始条件
及行号。三个编译单元直接包含的 `ios.h` 或 `sas.h` 仍对 NEC_98
无条件报错。双架构预处理探针确认选中输出不变，强制 NEC_98 并
预定义端口数后仍在上述头文件失败；最终双架构编译和全量测试通过。

### T99 S30 TLB 快照条件简化

`base/ccpu386/c_tlb.c` 在文件开头无条件定义 `FAST_TLB`；快照保存
和恢复中的两个同宏条件因此恒为真，已去掉其本地框架，保持拷贝路径。
原版自身的 `FAST_TLB` 条件保留；原始代码续接处恢复 `#line 124`。

### T99 S30 ROM 原始条件结构

`base/system/rom.c` 的 `rom_init` 恢复 XP 原条件的 `#else`；其内部
NTVDM 与 X86GFX 条件在本项目非支持配置下以单个 `#error` 代替，
保留既有 `#line 415`。支持配置的 ROM 初始化路径未变。

### T99 S25 第六层排除分支

`base/video/ega_writ.c` 在双架构中未选中的 `EGA_DUMP || EGA_STAT`
分支体改为 `#error`，保留选中的同级 `#else` 及其原有内层结构，
并保留诊断行控制；不改变当前编译路径。

### T99 S24 第五层保留条件框架

在 `keyba.c`、`ega_prts.c`、`ega_read.c`、`gfx_updt.c`、
`vga_prts.c` 恢复六个 XP 选中条件框架，保持选中代码和此前本地
补丁不变，并保留必要的诊断行控制；不增加新的设备行为。

### T99 S21 条件框架恢复

`host/inc/host_inc.h` 原 XP 子集直接保留非 NTVDM 的系统头，S21 恢复
其二层 NTVDM 条件框架：未支持的 NTVDM 主体以 `#error` 排除，非 NTVDM
头文件及 `#line` 保留。`base/inc/egamode.h` 同样恢复原 NEC_98
条件框架，排除 NEC_98 主体并保留已选声明。两项均是条件结构
差异，不新增产品行为。

### T92 S2 原始设备最小修复

相对 f55428f8，at_dma.c +4/-4、diskbios.c +2/-2、v7_ports.c +1/-1，
合计 +7/-7、净零行；镜像增删差异增加 14 行。分别恢复 DMA 自动重装地址、
正确拆分 CX:DX 16 位扇区数、明确 V7 启用位比较优先级。
rom.c 不改；新增生成 ROM 的完整 CS 防回归测试。

这三个文件相对固定 OpenNT 基线的总差异分别为 +84/-4、+2/-2、+2/-2，
合计 +88/-8，包含已有快照及视频修复。相对固定 XP 基线为
+835/-877、+23/-689、+36/-48，合计 +894/-1614；这些是升级前的
整文件差异，不能理解为本次引入量或已完成 XP 迁移。
计数使用同相对路径的 git diff --no-index --numstat；XP 三文件对象哈希
已与 a2f6d7c93 固定对象核对一致。源码、测试及最终资格见
[T92 proposal](../../../history/M9-T92-xp-sp1-softpc-mirror-rebase-proposal.md#s2-implementation-and-qualification-2026-10-15)。

### T88 S2 V7 扫描解释最小修复

相对 S1 的生产基线，`host/src/nt_graph.c` +1/-1、
`base/video/vga_mode.c` +6/-1、`base/video/v7_ports.c` +1/-1，
合计 +8/-3、净增 5 行。仅修改三个显示条件，沿用原 packed 绘制器、
四平面交错显存、dirty 更新器及硬件指针坐标换算；不增加状态或接口。
CPU chain4 临时关闭不再使 V7 packed 显示切换为 planar 解释。
CPU 读写及银行选择中的 chain4 条件保留，普通 VGA/planar 路径不改。

当前三个文件相对 OpenNT 的文本差异分别为 +62/-14、+9/-3、+1/-1；
这些总数包含已有修复，并非本次新增量。使用 `git diff --no-index
--numstat` 对照同相对路径原文件统计，不改写下文历史冻结总数。
新增 owner-local 回归经真实 SR4 端口验证 V7 66h--69h 模式、虚拟行跨度、
非零起始地址、完整/局部像素、CPU 显存访问和指针寄存器路径。
验收状态及最终验证见
[T88 proposal](../../../history/M9-T88-win31-file-manager-vga-width-transition.md)。
Compat 的新 surface 完整性修复最终由独立 S5 承接，不在此镜像增量中。

### T85 S1 InPort 增量

`base/keymouse/mouse.c` 相对 P1 新增 70、删除 80 行；相对
OpenNT 原文件为 +123/-44（包含既有设备快照边界）。它删除旧有限次
Windows IRQ burst 和后加的 8255 总线探测回显，以原 quick-event 调度
实现 InPort 定时器，并补中断使能、复位处理。下文 T61 的“支持 Win31
探测传输”是历史描述，不再作为该回显正确性的依据。真实更新版
Win1.01 驱动及 Win3.1 菜单输入已有探针证据；owner 明确批准快照采用
新格式、不兼容旧格式。S/T 尚未收口。范围、来源和验证见
[T85 proposal](../../../history/M9-T85-windows-101-startup-repair-proposal.md)。

### T70 S10 显示初始化修复

相对 S10 调研提交 `6541e43`，`base/video/vga_mode.c` +3/-2，
`base/video/v7_video.c` +3/-3，生产合计 +6/-5。前者使 planar
256-colour 的显示步长及 wrap 判定使用同一 plane 地址单位，不再
套用 CPU odd/even 的双倍单位；chain-four 和非 256-colour 不变。
后者先从 BL 提取模式号，再验证合法性；原 BL 的显存保留位继续供
原清屏逻辑使用。两处均留在原设备实现，没有 standalone/客户机分支，
不移动到 Compat 形成第二实现。T69 恢复原文件的历史记录不改写。
测试与运行证据见 [S10 记录](../../../history/M9-T70-S10-win95-display-startup.md)。

### T70 S9 在验增量

`base/system/timer.c` 的 `updateCount` 区分真实时钟推进与读数估算；估算
仍生成可见计数，但不得产生 wrap 通知或推进 activationTime。相对 S8
新增 8 行、删除 1 行，无客户机识别或 standalone 分支。固定时钟重复
读取九组回归通过双宽度；全量各 107/109，保留原有两项 package 失败。
冷启动已进入图形化设备配置；完整安装仍在验，不表示任务收口。
见[调查与验证记录](../../../history/M9-T70-S9-win95-first-boot.md)。

### T70 S7 交付增量

相对 T69 交付 `95c467a`，镜像五个文件 +23/-24，净减一行：
`call.c`、`iret.c`、`ret.c` 各用既有 `set_current_SP(new_sp)` 替换
operand-size 分支（合计 +3/-12），按新 SS 的 B 属性加载栈指针。
CALL 已由硬件检测现场确认；IRET/RETF 为同类源码修复，未声称各有完整
客户机复现。`c_intr.c` 已使用相同 helper，不增加差异。
`c_main.c` +16/-8 保留有符号 PIC 拒绝结果，并正确解引用 TLS `jmp_buf *`；
`keyba.c` +4/-4 补全 8042 C0 返回值及读空输出缓冲区后的 IRQ1 撤销。
这些是原设备/CPU 合同修复，无 Setup 条件或新 standalone 行为分支。
Compat 的 SAS allocation 与 VM restore rendezvous 保留在各自组件。
计数使用 `git diff 95c467a --numstat -- src/mvdm/softpc.new`，不改写下文
T61 的冻结原始差异总数。验证及局限见
[T70 S7 交付记录](../../../history/M9-T70-S7-stack-width-repair.md)。

T61 冻结镜像数量与全部边界处置见文末 **S13 最终归属复核**。
T63 S2 在原有 c_main.c 新增两个 CPU checkpoint 观察点（取指准备和 HLT），
以及回到这两个原始阶段的窄重入接线；保留 HLT 的 pending trap，不重复取指。
策略与嵌套计数不进入镜像。该增量和双宽度证明见
[T63 实施记录](../../../history/M9-T63-machine-snapshots.md)，不改写 T61 历史计数。
T63 S6 P8 在 `base/video/vga_prts.c` 增加 `+197/-0` 的
`DIVERGENCE(MVDM-VIDEO-SNAPSHOT-001)` 窄 port-ABI hook：它仅导出/恢复
固定宽度的视频寄存器与 C-VID latch 语义值，并通过既有端口处理器重建派生路由。
不得复制 bitfield carrier、GDP allocation、生成规则地址或 host resource；其余
snapshot 编排和 archive 所有权在 Compat。双宽度 checkpoint/full-suite 证明和完整
receiver 边界见同一 T63 实施记录。该增量同样不改写 T61 冻结计数。
S1 数字和待处理标记是冻结基线；S2–S6 的处置记录覆盖其历史状态，
不把已完成的候选继续算作欠账。

### T69 S1 显示更新边界

`host/src/nt_graph.c` 的原 `nt_start_update()`/`nt_end_update()` 各增加一条
`DIVERGENCE(MVDM-DISPLAY-TRANSACTION-001)` mechanical bridge，分别进入与结束
Compat 的 standalone DIB transaction。原始 `gfx_updt.c` 仍是唯一决定 update 范围、
调用顺序及 painter 的代码；bridge 不读取客户机模式、DIB 尺寸、dirty 来源或产品状态。
Compat 在 outer end 才把累计 damage 交给 VM copied-frame 路径。此窄改动替代 T69 S1
P2/P3 的来源分类逻辑，x86/x64 transaction 与 V7 frame smoke 覆盖 bind、嵌套、palette、
pointer 及连续未消费 damage；不新增原始机器行为分支。

T99 S15 将此既有事务桥的两个 Compat 调用替换为 host-update 入口；
硬件寄存器与原始画面主体仍由原代码处理，Compat 在外层事务内先移除
V7 指针、完成主体与必要的单色转换、再重画指针并提交。该桥只改变
host 调用目标，不增加原始设备行为分支。验证以 S15 任务记录为准。

### T69 V7 helper removal; retained painter geometry

S2 temporarily centralized three original V7 BIOS-mode conversions in
`v7vga_current_mode()`. S3 established that its input is BIOS bookkeeping,
not physical geometry, and the accepted host correction instead derives a
selected packed painter's width from its source-row contract: one byte is one
destination pixel. T69 S4 consequently restores `egavideo.h`, `ega_vide.c`
and `v7_video.c` to the selected OpenNT originals and removes the obsolete
`nt_graph.c` include. No helper, declaration or caller remains.

The retained `nt_graph.c` width diff directly checks the existing selected
packed painter; it neither decodes a BIOS mode nor duplicates painter
selection. The all-BIOS-byte packed-mode matrix continues to prove that a
changed bookkeeping byte cannot turn the same packed source state from 640 to
1280. This is the only T69 geometry port-ABI difference in this area.

### T69 S3 detached text-surface clear

S3 P2 另外撤回 S2 添加的 mode-change generation：它会使持续失效通知无限推迟
画笔选择。恢复 OpenNT 原始两 tick 倒数分支，删除两个额外字段及查询声明/实现。
生产 +7/-25；`gfx_upd.h` 恢复无文本差异。20 次持续失效通知测试修复前失败，
用于验证原版有界选择，不宣称已证明全部 Win3.1 交互故障的原因。

`host/src/nt_graph.c::nt_clear_screen()` 的原始 `FULLSCREEN` early return 只服务原
native Console host。Standalone 中这些 API 已由 Compat 转入唯一 text surface，因此该 return
会让客户机全屏后的 `cls` 根本不写入实际输出表面。只在 `SOFTPC_STANDALONE` 排除该 native
policy；所有状态仍走原有 Compat clear 函数。非-standalone 代码逐字保留。VGA smoke 覆盖
将 text surface 置满、把客户机 state 设为 FULLSCREEN 再调用原 clear，验证 80x25 全清。
同一 host-only guard 也在 standalone 下不再抑制 cursor-size metadata 更新；测试以原有
visible/hidden cursor state 验证 FULLSCREEN 仍更新 Compat metadata。不增加产品 cursor 状态。

## 冻结范围与复算

T61 S1，2026-09-16，SoftPC `893db1ef790548de4d391dc71a9e5df9cb4e05c6`
（生产内容与 T60 `3df951c` 相同）；OpenNT
`5e4619ab61c2aa76151e03973cce340be2933e61`。原始树所选路径工作区无改动。
比较 `src/mvdm/softpc.new/` 中全部 tracked 文件与只读 OpenNT
`nt/private/mvdm/softpc.new/` 同路径文件。旧表归档为
[M1 历史快照](pristine-divergence-m1-snapshot.md)，其中 overlay/旧任务号不是当前决定。

复算入口：`tools/Audit-MirrorDiff.ps1 -OriginalRoot <OpenNT softpc.new>`。
脚本只读、JSON 输出，不进入构建/测试依赖，也不生成源码。输出两端每文件 SHA256、
每个 hunk 的原始坐标和增删数；以冻结 revision 和路径即可重建完整 498 文件全集。
Git 2.49.0.windows.1，`core.autocrlf=false`、`core.safecrlf=false`、
`diff --no-index --no-ext-diff --no-textconv --unified=3`。

| 口径 | 文件 | +行 | -行 | 区块 |
| --- | ---: | ---: | ---: | ---: |
| 原始文本（不忽略空白） | 97 | 46,241 | 44,893 | 5,112 |
| 辅助内容口径（另加 `--ignore-space-at-eol`） | 97 | 23,779 | 22,434 | 5,138 |

第二行同时忽略 CRLF/LF 和行尾空格，不可称为仅忽略换行；不是替代第一行。
格式差异可将多个内容区块合并为整文件差异，因此原始区块数反而较少。
498 保留文件中 401 字节相等、97 不同；无同路径原始文件者 0。
原始 1,148 文件中的 650 未选入文件单列在脚本输出，不计作修改/删除。
原始增删合计 91,134，净增 1,348；辅助合计 46,213，净增 1,345。
这解释了旧报告约 46,219 的口径差异，不能据此声称生产代码又增加数万行。

十二组互斥汇总（辅助内容口径）：

| 组 | 文件 | +行 | -行 | 区块 |
| --- | ---: | ---: | ---: | ---: |
| C-VID 规则 | 34 | 22,025 | 21,985 | 4,891 |
| 其余 C-VID | 7 | 73 | 37 | 18 |
| CCPU | 15 | 241 | 65 | 75 |
| base/inc | 13 | 87 | 17 | 20 |
| BIOS | 2 | 18 | 7 | 7 |
| 通信 | 1 | 4 | 3 | 4 |
| 键鼠 | 4 | 68 | 21 | 14 |
| support | 1 | 0 | 50 | 5 |
| 系统设备 | 5 | 50 | 15 | 16 |
| 视频控制器 | 2 | 203 | 145 | 34 |
| host 头 | 6 | 136 | 43 | 15 |
| host 实现 | 7 | 874 | 46 | 39 |
| 合计 | 97 | 23,779 | 22,434 | 5,138 |

## 覆盖及处置规则

以下表中路径均相对镜像根。A/D/H 为辅助口径增加/删除/区块数，便于识别内容。
每行涵盖该文件全部 hunk；按源码顺序列出的原因覆盖其新增/删除内容。
格式与功能混在同一 hunk 时分别处置，不因 hunk 属于功能文件而保留无意义空白。
全体文件均另受 F 规则覆盖：与原版不同的换行、行尾、空白、纯缩进由 S2
验证并恢复；不重排原版、不删原版本来有的空行。原始格式可能增加当前行数。

- **R**：保留必要 ABI/已验证功能；S6 复核既有回归。不是声称每个注释字节必要。
- **F/S2**：无行为清理，须证明选中预处理 token 等价。
- **S3**：原分支恢复，先核对真实编译选项与双宽度预处理结果。
- **S4/S5**：独立宿主分支已知用途，但最小性尚未证明；对应阶段评估，不能提前标为必要。

## C-VID 规则：34 文件的完整模式证明

`sevid000..030.c`、`sinit011..013.c` 合计 +22,025/-21,985。
对每个文件在内存中逆向替换下列已枚举模式、去掉对应新增 include/两处解释注释，
再忽略空白比较完整文件：**34/34 完全相等**，无其他内容例外。
这证明分类穷尽，不证明替换本身行为正确；行为沿用既有 C-VID 双宽度测试。
脚本 `rule_patterns_match` 可复核；它没有写入原始/当前文件。

1. 固定 GDP 偏移解引用改为 `softpc_gdp_rule_slot`，保留原偏移及访问类型。
2. 动态 GDP 偏移同上，偏移显式 `unsigned int`，访问宽度 `sizeof(原类型)`。
3. 间接地址解引用改为 `softpc_gdp_rule_address`，保留原寄存器/类型。
4. LocalIUH 固定四字节字数分配改为 `calloc(原字节数/4, sizeof(IUH))`。
5. 仅 sevid019/020：移位字面量 `1` 改为 `(IUH)1`，匹配原生宽载体及原 sizeof 检查。

全部 R；GDP 槽位所有者为 `src/compat/cvidc/gdp_state.c`，访问声明为同目录
`gdp_rule_access.h` / `gdp_slots.h`；不能撤回而重新让 x64 指针挤入四字节槽。

| 文件（base/cvidc/） | A/D/H | 文件 | A/D/H |
| --- | --- | --- | --- |
| sevid000.c | 476/475/94 | sevid001.c | 451/450/86 |
| sevid002.c | 629/628/176 | sevid003.c | 718/717/195 |
| sevid004.c | 710/709/200 | sevid005.c | 690/689/163 |
| sevid006.c | 794/793/199 | sevid007.c | 992/991/214 |
| sevid008.c | 758/757/172 | sevid009.c | 445/444/128 |
| sevid010.c | 865/864/211 | sevid011.c | 617/616/158 |
| sevid012.c | 695/694/164 | sevid013.c | 753/752/214 |
| sevid014.c | 897/896/206 | sevid015.c | 715/714/207 |
| sevid016.c | 651/650/178 | sevid017.c | 462/461/127 |
| sevid018.c | 481/480/139 | sevid019.c | 608/604/131 |
| sevid020.c | 620/616/126 | sevid021.c | 741/740/131 |
| sevid022.c | 774/773/152 | sevid023.c | 510/509/109 |
| sevid024.c | 498/497/125 | sevid025.c | 733/732/160 |
| sevid026.c | 623/622/133 | sevid027.c | 565/564/126 |
| sevid028.c | 717/716/138 | sevid029.c | 582/581/134 |
| sevid030.c | 387/386/87 | sinit011.c | 441/440/21 |
| sinit012.c | 705/704/33 | sinit013.c | 722/721/54 |

## 其余 63 文件：内容原因与处置

| 路径 | A/D/H | 全部内容差异原因；处置 |
| --- | --- | --- |
| base/bios/reset.c | 14/6/6 | config 指针 ULONG_PTR；独立磁盘/设备拓扑；独立路径不安装旧 INT33 软件驱动，物理鼠标初始化保留。R |
| base/bios/tape_io.c | 4/1/1 | INT15 C0 配置表 ES 使用表所在段，不使用调用者 CS。R |
| base/ccpu386/c_bsic.h | 2/0/1 | c_getEFLAGS 声明。R |
| base/ccpu386/c_intr.c | 4/0/1 | T60 S1 拒绝 PIC -1，不把无效向量送 CPU。R |
| base/ccpu386/c_main.c | 115/16/25 | 独立模拟栈选择、声明；interrupt-map 接口；指令地址差值宽度；debug begin/retired；HLT 唤醒与时钟；执行节流/退出；clearHwInt；lifecycle enter/leave。R；空白 F |
| base/ccpu386/c_page.c | 22/6/12 | debug 成功内存读写观察点及声明。R |
| base/ccpu386/c_reg.c | 1/0/1 | stdio 声明。R |
| base/ccpu386/c_xcptn.c | 1/1/2 | yoda 声明；去除与 host_getenv 宏冲突的旧声明。R |
| base/ccpu386/ccpusas4.c | 4/0/1 | emm/host 及 host_sas_init/term 声明。R |
| base/ccpu386/cpu4gen.h | 14/13/14 | GDP 头；段寄存器 setter 和 flag getter 类型匹配真实 CCPU 定义。R |
| base/ccpu386/evid_c.h | 10/6/2 | 生成 callback 字段使用原生字宽 IUH。R |
| base/ccpu386/fpu.c | 12/6/5 | FPU_I64 参数指针；T60 S7 FIST64 符号/舍入及 memcpy 表示读取。R |
| base/ccpu386/ntstubs.c | 4/11/2 | 正确 cvidc include、stdio、GDP extern；移除与同时编译的 rom.c 和 fpu.c 中原版同名空函数重复的 copyROM/NPX 空 stub，避免重复定义。两处实现均为空，不能称作遮蔽非空实现。R；遗留空白 F |
| base/ccpu386/ntthread.c | 41/3/3 | 多层模拟退出到最外层；类型化 null 返回及宽度格式。R |
| base/ccpu386/popf.c | 3/0/2 | stdio 与 note_486_instruction 声明。R |
| base/ccpu386/vglob.c | 2/1/1 | 选择真实 Evid_c 和 GDP 声明。R |
| base/ccpu386/zfrsrvd.c | 6/2/3 | 地址/中断头、FLDENV 声明及函数签名。R；D6 不变 |
| base/comms/com.c | 4/3/4 | ioctl 指针 intptr_t。R；最后空行 S2 |
| base/cvidc/ev_glue.c | 12/9/7 | stdio/inttypes/GDP；指针格式；真实 BIOS 写签名；GDP 创建入口。R |
| base/cvidc/evidfunc.h | 19/17/1 | mark callback 显式 IUH 四参数；删除重复声明。R；S2核对重复声明恢复是否可减少原始差异 |
| base/cvidc/evidgen.h | 18/8/5 | 函数指针调用契约代替 IHP；typecast 宏。R |
| base/cvidc/j_c_lang.c | 8/2/2 | stdio/inttypes 与原生宽度格式。R |
| base/cvidc/j_c_lang.h | 7/0/1 | CrulesRuntimeError 显式声明。R |
| base/cvidc/sascdef.c | 4/1/1 | SAS vector 空槽与 c_IOVirtualised 实际结构对齐。R |
| base/cvidc/vglfunc.c | 5/0/1 | IFN1 在仅声明处生成有效函数原型。R |
| base/inc/ckmalloc.h | 0/0/0 | T100 S1 P74 restores fixed XP text; actual callers already include stdlib.h. |
| base/inc/cpu_vid.h | 15/2/2 | READ_POINTERS 选中 ABI；T60 S5 writer 声明。R |
| base/inc/egacpu.h | 17/2/3 | C_VID 字段类型及选中头，保留原有非 C_VID 分支。R |
| base/inc/egaports.h | 2/0/1 | T60 pel panning 查询声明。R |
| base/inc/emm.h | 6/3/1 | 宿主存储句柄 long→IHP。R |
| base/inc/gmi.h | 14/0/2 | C_VID 内存 handler 类型。R |
| base/inc/host.h | 4/1/1 | host_memset 参数与真实实现一致。R |
| base/inc/host_com.h | 3/2/2 | intptr_t ioctl 参数及对应注释。R；注释前空格 F |
| base/inc/ica.h | 2/2/2 | CPU_40 已提供中断枚举，避免重定义。R |
| base/inc/ios.h | 1/1/1 | 独立机器完整 64K I/O 地址空间。R |
| base/inc/sas.h | 5/3/2 | overwrite 声明及 Length_of_M_area PHY_ADDR。R |
| base/inc/timeval.h | 4/1/1 | 与选中 host_time 的 long 参数契约一致。R |
| base/inc/video.h | 10/0/1 | 非 NTVDM stream state 声明。R |
| base/keymouse/keyba.c | 4/4/2 | 仅缩进与行尾，整文件恢复 S2 |
| base/keymouse/keybd_io.c | 17/7/3 | 地址转为 Start_of_M_area 内宿主指针，SAS 操作仍用物理地址。R；MONITOR phy_base 纯缩进 S2 |
| base/keymouse/mouse.c | 34/1/5 | InPort 检测传输/复位支持 Win31。R；多余空行和 toggle 缩进 S2 |
| base/keymouse/mouse_io.c | 13/9/4 | host_memset 参数；guest mask 地址不用宿主 pointer 运算。R |
| base/support/ios.c | 0/50/5 | 原 NTVDM getIO/连接/断开/扩展 adapter 条件块被删；S3 验证后恢复 |
| base/system/cmos.c | 4/6/3 | config 指针与实际硬盘设备类型查询，不硬编码 C3/D4。R |
| base/system/ica.c | 25/2/5 | 独立 PIC INTR 撤销及 CCPU IRET bookkeeping。R；单调用花括号、空行 S2；stdlib 需核对用途 |
| base/system/idetect.c | 5/1/1 | vdm.h 经选中 include 路径。R |
| base/system/rom.c | 11/6/6 | config 指针、原生字符串长度。R |
| base/system/timer.c | 5/0/1 | 零延迟最小一单位，防止 quick-event 递归。R |
| base/video/gfx_updt.c | 189/145/31 | T60 S3 dirty 原始地址、split/wrap；S4 pan 前置依赖。R，不撤回已测矩阵 |
| base/video/vga_prts.c | 14/0/3 | T60 pan 查询及 split cancellation。R |
| host/inc/cfpu_def.h | 58/5/3 | 小端位域/字序；独立 fenv 宏接口。R；删掉的旧注释/空行 S2核对恢复 |
| host/inc/host_cpu.h | 33/32/2 | 小端 byte 顺序、CCPU 写函数精确类型 R；非 CCPU 压缩声明恢复 S3 |
| host/inc/host_def.h | 20/2/3 | stdlib/host_simulate；独立 host 选择、CPU_40 选择。R |
| host/inc/insignia.h | 12/1/2 | IHPE 指针宽、仅规则 IUH 原生宽、STRINGIFY 重定义保护。R |
| host/inc/nt_event.h | 4/1/1 | 隐式 extern 明确 BOOL。R |
| host/inc/nt_graph.h | 9/2/4 | 独立单执行器不取 NT mutex；pan 接口；stream BOOL。R |
| host/src/nt_cga.c | 19/2/4 | 标准 painter 选择、DIB出口、空矩形保护、非法尾逗号。R；缩进 F |
| host/src/nt_ega.c | 43/15/7 | DIB 出口；T60 bounds 和 pan。R |
| host/src/nt_graph.c | 67/12/11 | DIB 头、DAC 位宽声明、static 前置声明、独立 surface 初始化、V7 几何及调色板。R；文件头空行/中间空行、禁用旧 DIB 分支及尾部匹配 endif S2；VRAM 注释是否必要一并核对 |
| host/src/nt_keycd.c | 449/0/2 | standalone 重复映射表、KeyMsgToKeyCode、scan1 入口及分支闭合；S4，不先判定全部必要 |
| host/src/nt_munge.c | 29/1/5 | DIB/控制器头、T60 四平面 pan helper、两路径使用。R |
| host/src/nt_sound.c | 222/0/2 | standalone 声音状态机/clock/host tone、gate 入口及分支闭合；S5，不先判定全部必要 |
| host/src/nt_vga.c | 45/16/8 | DIB 出口、T60 四 painter 边界/单位/源界限。R |

## 收敛检查与限制

97 行文件单元 = 34 模式证明 + 63 逐文件内容审查；401 同字节文件无需功能归因。
每个原始 hunk 的格式差异由 F 覆盖，内容由以上同路径记录覆盖；不能把辅助区块数
误当作原始区块数。S2–S5 的待验证处置不是 S1 已实施修复。

18 个此前仅尾部空行文件由 T60 `3df951c` 恢复，已进入 401 同字节集合。
生产、测试、保护路径在 S1 不变；保留 T60 已手测 EXE，不宣称新构建：

- x86 SHA256 `4795C30678FCB092E728179D828B9A5A3B737A16E04AB160D19153A3C28874C9`
- x64 SHA256 `02A828C3CD9D99EDE9A1186C9B1B9F1A0B32AB1A36C8B9DD9B9BE8828437CB14`

S6 必须以同工具/口径复算；恢复文件由“差异”转为“同字节”时仍保留其处置记录。
S4/S5 若评估保留，须记录为什么比外移/复用更简单，以及行为验证；不可仅写“必要”。

S1 执行验证：工具复算两遍总数一致；完整规则模式 34/34；通过 T60 3df951c 的
18 个 mirror 变更路径逐一哈希确认全部与原始相等；双 EXE 哈希如上；
文档治理和 `git diff --check` 通过。源代码与测试零改动，未运行新的产品测试。

## S2 实施证据

已恢复 keyba.c 两处原始缩进；删除 nt_graph.c 文件头空行、禁用的 standalone
DIB 分支及匹配 #else/#endif。未改真正执行的 graphicsResize 内容。
两宽度使用当前 CMake flags.make 的 compiler/defines/includes/flags（含 keyba
的原有 -iquote）执行 `-E -P`，保留字符串/字符及 token 边界、去掉空白后 SHA256：
修改前后均一致。

| 宽度/文件 | 前后同值 SHA256 |
| --- | --- |
| x64 keyba.c | B33E33F6E9C6B92548E20C9ADFDF596E8F4376AD415B4AE0B2DC9D6788529B6B |
| x64 nt_graph.c | 57E8D36C20A767BBA77197A54D8B658A7E0058A8A174180227044E65BFBE1B09 |
| x86 keyba.c | C266EFD8324F8454D2AC1E738067729E3F5670049D56B145633271496153ABF8 |
| x86 nt_graph.c | 88D27DE4CCAEBCD2FA15B5EB62DF84DA6C2CC754FB5716641841296A0CCFF053 |

临时只读预处理探针位于 build/t61-s2，证据保留后删除。首次探针的 PowerShell
单字符串 splat 错误、x86 DLL PATH 缺失已修正后重跑；不作为产品构建失败。
keyba.c 已恢复原始行尾及第一行原有尾空格，SHA256 与 OpenNT 完全相同：
`D3326210BE154866924CA99F1E44E0A76E9A912E15975305804F6B59C4CF7953`。
又恢复 com.c 两处缩进/末尾空行、keybd_io.c MONITOR 分支缩进、mouse.c 空行及
原有 toggle 初始化缩进。两宽度预处理 token 指纹前后相等：

| 文件 | x64 | x86 |
| --- | --- | --- |
| keybd_io.c | B9C74FE2B584B3DA9EB5D306A16808696E1B5C98030DDF38FB8E16C23B0164F8 | 41F0835F74535FDD1706495F7065F0E703083CB1FC9B15AB90F1378EAC2B97F2 |
| mouse.c | 47FC8BD0EA97204FE7DE53B6CE6C41A3C3DAE6A0B3C8ADAD9724CD6BF9193272 | DAA2CFBB8348429C9C8128BC8240F858858574180865CE9CA6192D3D3F06BE98 |
| com.c | 59750A835947E2120B7AC1DFC3294E701933786A0714907216380EED11B4C135 | 34F78A89C895C8206DE0D0DCD23A8F21823A8BD3D047B0FADD29F52021CD13BF |

全镜像 C/H 扫描：原版没有混合换行文件。48 个当前文件按其各自原版换行格式
还原，使用单字节无损编码，逐文件断言去掉 CR 后内容完全不变。Git 的自动换行
规范会隐藏其中大多数工作区字节差异；此项不能冒称 48 个新的 tracked 内容修复，
也不能保证其他 checkout 配置仍有相同原始字节统计。S6 会同时给出辅助内容口径。
后续 S2 清理：恢复 cfpu_def.h 原有注释/空行、host_com.h 注释内缩进、ica.c
原有空行和单调用外括号；删去 ica.c 已由 host_def.h 提供的重复 stdlib include；
删去 nt_graph.c 不改变代码的新增 VRAM 说明，恢复原有调色板更新后空行。

ica.c 删除括号是唯一选中 token 变化；作用域内仅一条无局部声明的函数调用，
无宏展开多语句。两宽度 `-S -o -` 生成汇编前后相等：
x64 `249B3DA64C14E1C008ECDE23EFCA4A4E49644B245FB53E9D6E880E37D8701A0E`；
x86 `62851A486344075259F5BBDA1B77513B60269588AB392D7A9F15A4FF542ED726`。
删去重复 include 后预处理结果相对括号清理后不变；FPU、nt_graph、com 的
注释/格式修改预处理结果不变。全部 C/H 用 `--ignore-space-at-eol -U0` 扫描
纯空白区块，最后两处命中为 ica/nt_graph 已恢复的空行。

其余候选明确保留：ntstubs.c 空行是删除旧 stub 后保留的原始行，继续删会增加
原始删除 diff；evidfunc.h 四条重复声明若恢复仍必须改成新 ABI，每条都会新增
一行差异而不会减少原始删除量，因此不恢复；34 规则文件必要替换同行内的空白
不另做无意义全量改写；host_cpu.h 非 CCPU 声明及 ios.c 留 S3；键盘/声音留 S4/S5。
必要功能解释注释保留，不以删去理由来伪造简洁性。

S2 构建前复算：402 同字节，96 差异文件；原始口径 +23,770/-22,442、5,131 区块；
辅助内容口径 +23,749/-22,421、5,127 区块。辅助口径相对 S1 减少 43 增删行、
11 区块、1 文件。原始口径的大幅降低主要是 checkout 行尾恢复，不能混为功能精简。
实际 tracked 生产改动为 8 文件 +17/-34，净 -17；测试源码 0。保护目录零改动。
`cmake --build --preset tests-x64/tests-x86 -j 8` 双宽度通过；串行 CTest 各
97/97 通过（x64 92.25s，x86 71.41s），包括 PIC、键码、鼠标、VGA、x87、BOP
和固定包测试。保护目录、用户 INI/媒体零改动，外部只读参考工作区仍干净。
`git diff --check` 唯一发现是恢复 keyba.c 第一行原版尾空格：这是原始镜像
逐字节一致所需的例外；排除此文件后无发现。两份临时预处理脚本已删除。
文档门禁不允许提前创建当前 S 的收口历史，故实施证据先留本账本，实际提交
审查完成后才登记历史/下一 S。不能把仅实施验证称为协调者收口。

固定 EXE SHA256：
- x86 `4D065ECBAF5CBD6B14E5B07876502CEBC343CEBE93E318FC2CE6CC1F571DEBD8`
- x64 `4D72F82800CAD5326217AB5F960611621F2990194904D2737FCB69DE9536D424`

## S3 实施证据

仅恢复 ios.c 的 50 行原始 NTVDM 条件块，以及 host_cpu.h 非 CCPU 分支的
原始声明排版（+32/-10）。当前生产净 +72，不是新增实现；与原始内容差异
则减少 92 增删行、4 区块。ios.c 已无内容差异；未选中的 NTVDM/非 CCPU
分支不宣称运行验证。必要的 CCPU 原型及小端寄存器布局保持不变。

真实 CMake 命令使用 CCPU、不定义 NTVDM；ios.c 的 `-E -dM` 再次确认。
遍历当前 build.make 的真实编译规则及其 .obj.d（不是残留旧对象），两宽度
各找到 57 个 ios.c/host_cpu.h 受影响编译单元；按各自 flags.make、includes
响应文件及原有 custom options 运行 `-E -P`。字符串/字符保留，token 间以
LF 分隔后 SHA256；逐项前后 57/57 相等。输出记录按探针遍历顺序、无末尾 LF
的整体指纹（内容为 `width object-path SHA256`）：

- x64 `A7D46BD531EFB60A97C2129350425C15C86321CD09B4FD1D2141D998F64D07DC`
- x86 `583342F8652694DD84C5698B72BB50FE6309B323BA664EB5992D20C97FE3ACF1`

双宽度构建通过；新 EXE 与 S2 6df4104 的 `.text`、`.data`、`.rdata` 各段
SHA256 全部相同，不仅是测试未发现变化。x64 首次全测 96/97，package-smoke
stage=14（启动后的 ver 未出现 Version，最后屏幕已有 C:\\>）失败；随后同一
EXE 连续五次包测试通过。保留此观察，不把失败归为本次新增代码，也不宣称
已修复包测试时序。最终完整套件 x64 97/97（55.15s）、x86 97/97（69.59s）通过。
探针初次 custom option 被 PowerShell
展开为字符已改为显式数组后重跑；这是探针错误，不是源码失败。

同类删除条件指令全树扫描命中 reset.c、c_main.c、ica.h、ios.h、ios.c、
cfpu_def.h。除本次 ios.c 外，其余是仍生效的设备初始化/TLS 模拟栈/CPU 类型
冲突/64K I/O 范围/浮点环境边界，均保留，不能作为“未选中原始分支”恢复。
直接 host_cpu.h 引用只有 cpu4.h；实际消费者由编译依赖覆盖。保护共享目录不变。

最终辅助内容口径 +23,739/-22,339、5,123 区块，95 个文件有非行尾差异；
当前 raw 工作区口径 +23,857/-22,457、5,130 区块，402 同字节/96 不同字节。
ios.c 行尾仍受 apply_patch/checkout 影响，不将内容恢复冒称所有工作区字节恢复。
生产 2 文件 +82/-10，测试源码 0；无新路径。文档及 diff-check 通过。
临时探针在保留上述指纹后删除。固定包 SHA256：

- x86 `58DEB3A11B297A9A2288B73681478A65403432D79F51E952426C614B2394E32E`
- x64 `08D3F83AAE6D64BB1FF0BD73115874E6E40D4E03CE7FDE457284928B543700D2`

## S4 实施证据

键盘冻结全集为 nt_keycd.c 的两份 Scan1ToKeynum、Scan1ToKeynumExtended、
aNullCharScan、aNumPadSCode 以及 KeyMsgToKeyCode；四组表和转换函数逐项
确认与原始文件相同。删除独立分支的重复 corpus，直接使用原始定义；仅隔离
NT 头文件与未使用的 BiosKeyToInputRecord，并保留现有 scan1 窄入口。
原始 BIOS 转换代码没有删除，也没有启用 NT 服务。四组表现在各只有一个定义。

唯一生产调用为 vm/input.c 的 KeyMsgToKeyCode，以及 compat/keyboard.c 的
softpc_host_scan1_to_key；前者仅在 VM 边界复制扫描码/扩展标志，后者保持
0x7f 掩码和 make/break 分派。两者均未修改；不存在新的表、队列或转发层。
选中编译单元的真实 CMake 参数运行 -E -P，词法 token 指纹前后相同：

- x64 `DF06D4FE4669C2F15D4508E277532E0B58B706C2A16CC9667E60020089769122`
- x86 `ABD73385ECD02FDC5769F1EECA7B6836DAF386D3DA291DB92C21B51A0153A2DA`

原始内容差异由 +449/-0、2 区块降为 +13/-0、3 区块；减少 436 行差异，
区块增加是从大复制分支改为三个局部编译边界，不代表功能增加。raw checkout
仍有行尾造成的 +19/-6，最终 S6 单独对账。生产 1 文件 +11/-447，净 -436；
测试 1 文件 +34/-0：完整 133+84 表项的 FNV-1a 指纹、普通表窄入口一致性、
每项 8 种修饰组合与 make/break 等价。测试不依赖外部源码或重复映射表。

同类扫描发现原版 KeyMsgToKeyCode 的两个 `> sizeof` 判断允许等长索引越界，
这是原版和精简前均有的行为，未混入等价精简；已转 TODO，需独立输入安全准入。
未声称该边界安全或真实 RDP 手测通过。探针的 x86 初次因工具链 PATH 缺失失败，
补既有 mingw32 路径后重跑成功；指纹计算初版的 PowerShell 整数掩码错误已纠正，
没有更改生产算法。四组原始表的完整比较也独立通过。

双宽度构建通过，全量 x64 97/97（80.34s）、x86 97/97（69.35s）。
文档门禁及 diff-check 通过，共享四目录、INI、媒体未改动，外部树干净。
固定 EXE SHA256：
- x86 `29FBE2B2C13182D54520388239C4933431BEC8F2E2B3236A7733CDB567FB0133`
- x64 `CDCAF22C812B26122DB4EC3C24B4A6422F2284B22F8194848BA85AB95F914E14`

## S5 实施证据

有限对照全集为 nt_sound.c 的全部状态/函数、Compat 的 timer gate/heartbeat/
audio sink 以及原始 ppi/reset 调用者。按职责处置如下：

| 成员 | 唯一所有者、处置及证明 |
| --- | --- |
| FreqT2/PpiState/T2State/LastPpi/FreqPpi/ET2TicCount/PpiCounting | 共用原始全局定义；不迁移或复制设备/声音状态 |
| BeepLastFreq/BeepLastDuration，PulsePpi 两个 static 计数 | 共用原始缓存与局部状态；重复请求、脉冲计数/超时验证 |
| host_alarm/host_ring_bell | 原版正文，仍为 MessageBeep/config 入口；受控测试覆盖开关 |
| PlaySound/host_timer2_waveform/HostPpiState/PulsePpi | 原版正文逐函数文本比较相同；音高/PPI/平滑算法未重写 |
| InitSound/LazyBeep/PlayContinuousTone | 共用原始状态逻辑，仅条件隔离 NT beep handle/create/ioctl/close |
| GetPerfCounter | standalone 保留原有 GetTickCount()*10 换算，局部函数使用原始调用名；未引入新时钟 |
| host_enable_timer2_sound/host_disable_timer2_sound/timer2_gate | 现有三个接入口原样保留，只操作上述同一状态；ppi/reset/Compat gate 消费 |
| OpenBeepDevice/hBeepDevice/BeepCloseCount | 原始 NT 路径完整保留，standalone 不编译；不声称 NT 运行验证 |
| Compat audio worker 与平台 heartbeat | 完全未改；仍仅呈现声音/调用 PlayContinuousTone，不新增线程或 state owner |

受控 sound-state 测试先在精简前两宽度通过，再验证精简后：真实 nt_sound.c
包含进独立单元测试，只替换宿主 clock/bell/tone 和配置查询；没有复制算法或
依赖外部源码。覆盖重复 tone 抑制、短 click 清缓存、200ms 脉冲累积/1008Hz
平滑结果、连续声音超时、PPI/Timer2 gate、频率边界、InitSound 和配置铃声。
特意保持原始 equal-tick 分支会清计数的行为，不借精简更改原有时钟语义。
现有 sound-smoke 继续走原始端口/PIT/reset；audio lifecycle/failure 测试保留。

六个上述原版正文函数逐一比对相同。剩余条件分支只隔离 NT 资源，不删除原始
实现；没有第二 LazyBeep/PlaySound/PulsePpi。内容差异 +222/-0 降至 +64/-0，
减少 158 行；生产 nt_sound.c +62/-220，构建测试接线 CMake +9/-0，新增测试
源码单列统计。Lib/Common 四目录、App/VM/Compat、配置媒体均未改。
测试接线初版碰到无 include guard 的原始 host_def 重复包含，以及 K&R 原型
默认提升，已只修正测试接线；未为测试改动原始头文件。首次配置误用了 build
preset 名称，改用现有 configure preset 后成功，不归为产品失败。

新增测试 77 行，构建接线 9 行；生产净 -158，三者合计净 -72。双宽度构建
成功，完整 x64 98/98（82.24s）、x86 98/98（71.34s）；文档门禁和 diff-check
通过。未新增临时源码/媒体，原始外部参考工作区仍干净。
固定 EXE SHA256：
- x86 `86F32C392BE284A14DE5025D3BCD34BDB33E1BB0266C9C902432AA7AF4911624`
- x64 `0D5C7D57412DB0DC89FF7FAC25155480FB084A07E0402819B56AE683C41525EF`

## S6 最终复核

同一 498 文件全集、同一 OpenNT revision 和同一工具参数复算。恢复已修改文件
自身的原版 LF/CRLF 风格后，raw 与辅助内容口径一致：403 文件逐字节相同、
95 文件不同、无来源文件 0、未选入原始文件 650。没有通过删文件降低差异。

| 口径 | +行 | -行 | 增删合计 | 净增 | 三行上下文区块 |
| --- | ---: | ---: | ---: | ---: | ---: |
| S1 raw（历史 checkout 行尾含噪声） | 46,241 | 44,893 | 91,134 | 1,348 | 5,112 |
| S1 辅助内容 | 23,779 | 22,434 | 46,213 | 1,345 | 5,138 |
| S6 raw 与辅助内容 | 23,141 | 22,335 | 45,476 | 806 | 5,132 |

以可比的辅助内容口径计算，减少 **737 行增删、6 个区块、2 个差异文件**。
不把消除 checkout 换行噪声算作数万行功能精简。区块合并/拆分会改变数量，
不代表功能数。剩余 34 个规则文件仍为 +22,025/-21,985、4,891 区块，
完整逆模式比较 34/34 通过、例外 0；T61 未修改这些文件。

### 原始请求、剩余差异和最终处置

S1 表的 97 个文件单元仍是完整归因全集。keyba.c、ios.c 已转为同字节；
以下 12 文件采用更新的 A/D/H，其余 83 个剩余文件沿用 S1 原因/数值：

| 路径 | 最终 A/D/H |
| --- | --- |
| base/comms/com.c | 3/3/3 |
| base/inc/host_com.h | 3/2/2 |
| base/keymouse/keybd_io.c | 16/6/3 |
| base/keymouse/mouse.c | 32/0/4 |
| base/system/ica.c | 19/0/2 |
| host/inc/cfpu_def.h | 58/1/3 |
| host/inc/host_cpu.h | 23/0/3 |
| host/src/nt_cga.c | 18/1/4 |
| host/src/nt_ega.c | 40/12/7 |
| host/src/nt_graph.c | 51/11/7 |
| host/src/nt_keycd.c | 13/0/3 |
| host/src/nt_sound.c | 64/0/10 |

所有历史 F/S2、S3、S4/S5 候选已作出明确处置：

- 18 个末尾空行文件在 T60 已恢复；S1/S6 哈希核验，不再次删除原版空白。
- S2 恢复 keyba、com、host_com、keybd_io、mouse、ica、cfpu_def 原始格式/注释；
  删除 nt_graph 禁用 standalone DIB 分支。保留正在执行的原始 DIB 路径和必要说明。
- ntstubs 的空行原版就存在；不删。evidfunc 重复旧声明的 ABI 不正确，恢复它们
  会破坏契约；重复加入修正后的声明也不能消除原声明删除，保留单份正确声明。
- S3 完整恢复 ios 的未选中 NTVDM 分支、host_cpu 非 CCPU 原版声明，保留必要
  CCPU 类型。选中预处理与双宽度代码/数据等价；未声称 NTVDM 运行验收。
- S4 复用原始键盘表/算法，仅保留 NT include 隔离和现有窄入口，原始 +449 降至 +13。
- S5 复用原始声音状态机，仅隔离 NT beep 资源、保留已有宿主出口，原始 +222 降至 +64。
- S6 对全部非规则差异文件按零上下文逐 hunk 比较恢复候选，补回 nt_cga 一行、
  nt_ega 三行原始缩进；不改非法尾逗号修复及 T60 painter 边界。实际 Git delta
  恰好四行前导空白替换，去掉前导空白后删除/增加行逐字相同；没有改 token。
- 必要编译/指针/C-VID ABI、CPU/debug/HLT、BIOS、鼠标、PIC、timer、FPU 和绘制
  差异按 S1 的 R 原因保留。未因缩减统计撤回 D6 或改用新模拟器。
- 原始 keycode 等长索引缺陷仍在 TODO，属于需另准入的行为修复，不混入等价精简；
  既有三个 Queue 候选未改变顺序，Win31 display roundtrip 不宣称本任务修复。

### 代码与所有权审计

按 `git diff --numstat 893db1e -- src test CMakeLists.txt tools` 计数：
生产镜像 14 文件 +176/-715，净 -539；测试 2 文件 +111/-0；构建接线 +9/-0；
三者合计净 -419。只读审计工具另计 +89，不参与构建、不生成源码。
S6 自身生产 +4/-4，净 0。各阶段原始 diff 变化见 S2–S5 的前后证据；
恢复 ios 增加当前源码 50 行，却消除原始 50 行删除，符合本任务而非压 LOC。

App/VM/Compat、Lib/Common 四目录、INI 和媒体相对 893db1e 无修改；
没有外移复制实现、第二状态 owner 或新适配层。外部 OpenNT 工作区干净。
全部保留路径及 650 个未选入路径范围未变。构建仍直接使用 src，未增加 overlay。

最终验证和固定 EXE 指纹见下方交付记录；手动 GUI/声音/RDP 验收仍由用户进行，
自动测试不替代这些人工体验结论。

### S6 交付验证

双宽度 tests-x64/tests-x86 构建通过；串行完整 test-x64 **98/98，82.54s**、
test-x86 **98/98，72.11s**。包含原有 IRQ、BOP、VGA、x87、重启、输入、
声音及包测试；文档治理和当前 diff-check 通过。零上下文 hunk 内唯一对应
删增行的纯空白候选全树扫描（规则文件另受完整模式证明）最终为 0；这不是
声称任意理论重构再也不能减少差异，而是已准入候选和同类格式问题全部处置。
本阶段无诊断临时目录遗留，未清理其他任务的 build 目录。

固定 EXE SHA256：
- x86 `33F5E099C169A9509F7A6D3C938A500BCFA17ECDE7220815917F380EFCA23D81`
- x64 `D05DFAC42A81D687CC3E979BF6C47222F3A65FF6C6F59FCC7D7D0C58FF91F862`

## S7：剩余镜像与 VM/Compat 双向归属审计

### 范围、证据和限制

代码基线 `34f7182817d39a76adde7a963569caf0f8330122`，OpenNT revision
仍为上述 `5e4619ab61c2aa76151e03973cce340be2933e61`。本阶段只修改文档。
复跑 Audit-MirrorDiff：498 保留、403 字节相同、95 不同、无原路径者 0；
+23,141/-22,335，5,132 区块；34 个规则文件模式逆比较全部通过。
95 文件沿用 S6 逐文件/hunk 原因，源码未变；本次额外核查这些差异与外部
状态、重复声明和宿主支持的关系，不声称重新运行了全部设备语义测试。

VM 9 文件/880 行，Compat 39 文件/7,326 行，共 48 文件/8,206 物理行。
计数：git ls-files src/vm src/compat 后逐文件 ReadAllLines().Length，含空行。
读取实现、声明、CMake 实际 source/include/defines，并对候选全树搜索生产、
测试、构建引用；生成头用完整原始 diff 与宏规则核对，不凭首段推断全文件。
未选入原始文件按名字/符号定位候选，检查其依赖和行为阻碍；这不是对原始
650 文件每一个未使用功能的重新认证，也不是已经证明候选替换行为等价。

### 结论 A：优先去掉重复和无消费者实现

1. **两份大头文件重复，1,583 行不是全部必要适配。**
   `compat/ccpu/legacy/gdpvar.h` 702 行，与已保留
   `mvdm/softpc.new/base/cvidc/gdpvar.h` 698 行仅末尾 CurrentUniverse、
   TraceVector/GDP_SIZE、GDP_PTR 等不同；前者不是 ccpu386/gdpvar.h 的同义副本。
   `legacy/sas4gen.h` 881 行，与已保留 `base/cvidc/sas4gen.h` 837 行相比
   增加 sas_touch、VirtualiseInstruction、IsPageInstanceData 类型/槽位/入口。
   当前 CMake 先搜 legacy，cpu4gen/sas.h 的尖括号 include 因此选中副本。
   建议以已有镜像为声明唯一来源，GDP 的少量覆盖收在已有 gdp_slots.h；
   不新增 wrapper 层。SAS 的 struct 槽位不能靠事后宏补齐：要么确认无调用的
   空槽可同步去掉，要么在镜像保留窄 ABI diff，删除整份副本。
   后一方案会增加约 44 行镜像声明差异，必须单列取舍，不伪称所有指标都减少。
   预计总体可少约 1,500 行重复文本，不是删除 GDP native-width 实现。
   实施前需证明每个 translation unit 的 include 选择、SasVector 大小/槽位、
   GDP 宏展开与选中行为；保留 sascdef 的 c_IOVirtualised 槽位对应关系。

2. **已确认没有外部调用者的六个实现。**
   `dib_surface.c:130` 的 resize 与 `:271` 的旧 palette setter，全树只有定义和
   声明；生产是 bind + set_palette_entries。前者还复制了 bind 的几何/指针设置。
   `keyboard.c:39` 的 keyboard_reset 只有定义，实际 reset 调原始 reset()。
   memory.c:32–54 的三个 softpc_xms_* helper 仅相互调用，生产/测试没有入口，
   也是未接线残留，不是当前使用中的 guest XMS 实现。
   建议连声明一起删除，合计约 100 行量级；不删实际 bind、palette-only dirty 通知或
   stale 8042 清理。需链接符号/全套测试复核，不能据名称把原始 reset 初始化也删掉。

3. **测试维持的旧壳与无效字段。**
   `compat/status.h` 18 行只由 presentation_shutdown_smoke 使用，测试并未调用
   现有 Common 的真实终止边界；不应继续把它当产品退出路径的证明。
   `softpc_presentation`/machine_options.presentation 没有生产读取者，显示政策
   已在 App/Common；应删除并修正测试初始化。单字体 API 两层包装仅 VGA 测试
   调用，生产使用双字体；测试转用双字体后可去掉约 20 多行包装。
   `legacy/PigReg_c.h` 71 行只在 c_getset.c 的 PIG 条件下 include，当前构建没有
   PIG；它与原始 host/inc/mips/prod/pigreg_c.h 仅 LDT_limit 宽度不同。
   当前不应为这个未选中测试模式新增镜像文件；可移除不支持构建的残留头，
   如未来恢复 PIG，再单独记录来源/ABI。不能宣称两份 PigReg 完全相同。

4. **小范围本地重复，应就地合并而非增加公共工具层。**
   machine.c 的 set_floppy 在初始化前/后重复提交路径及 options；保留条件 attach，
   成功后共用一次路径提交。keyboard_scancode 查表后共用 keyboard_key 的 up/down。
   HDD read/write 的参数、扇区长度和范围检查相同，可用本文件一个验证出口，
   保留不同读/写操作。serial/parallel 的路径复制虽相似，资源状态/失败含义不同，
   不值得为十余行再引入跨设备 helper。frame 两处 RGB 打包也不值得建立转换层。

### 结论 B：双向职责归属

| 方向 | 实际位置与判断 | 建议与保留边界 |
| --- | --- | --- |
| Compat → VM | machine.c/.h 是 499+139 行的独立机器 create/reset/run/destroy、配置持有与查询边界。生产入口来自 vm/driver.c/input.c；MVDM 不调用 softpc_machine_*。 | 现行架构允许它作为 Compat machine boundary，并非当前禁止依赖；若收紧为“Compat 只实现原始 host 合同”，应将这组内部 backend 编排移入 VM，不再保留转发副本。迁移本身不减行数；media 类型需要消除反向头依赖（可直接采用已使用的 Lib storage mode），host 回调/资源仍留 Compat。不得把原始 reset() 再实现一遍。 |
| Compat → VM | memory.c:86 的 debug_memory 是 Common 32-byte debug 请求的预检事务，唯一生产调用者 vm/debug.c。 | 32-byte 上限/整体预检更偏 VM debug 适配；可随 backend 一起归 VM。SAS/ROM/A20/page translation 仍调用原核心，RAM 分配留 Compat；优先复用原始 sas_memory_size 查询，避免为迁移新建转发 API。搬迁需保护“不触发 #PF/CR2、不部分写入”契约。 |
| VM → Compat | driver.c:202 根据半宽 dirty 矩形修改 graphics_visible_width，保留三个几何缓存字段；nt_graph.c:1593 又已按 V7 原始 mode table 修正宽度。 | 这是重叠的宽度推断，不是已证明无用。dirty 只表示更新区域，不应成为第二个模式定义。先覆盖 V7 60h–69h、标准 VGA、partial dirty 与切换；若宿主 DIB 已报告准确尺寸则删 VM 猜测。若仍有异常，把修正留在唯一 surface 生产者，不在两侧猜。 |
| 镜像 → Compat | nt_sound.c:49 新增 GetTickCount()*10 的宿主时钟实现。 | 可移到现有 audio.c，原始 IMPORT GetPerfCounter 已存在；单独迁出约 4 行，不产生新 wrapper。原始 PPI/Timer2 状态机仍留镜像。尾部三个窄入口访问原始声音状态，不把整个状态机搬出再复制。 |
| 镜像 → Compat | nt_graph 的 detached lifecycle guard、原始 c_main 的 clock/wake/debug/HLT 调用点。 | host 政策实现已主要在 Compat/VM；镜像调用点是必要接线。CPU 的三个 safe-point 不能因文本相似合成一个执行时机。可以考虑在 Compat 合并相同 clock/wake 消费体，但不能声称简单删 hook 即等价；收益小，非优先。 |
| Compat → 镜像 | legacy gdpvar/sas4gen 的原始主体。 | 原始主体应复用已有镜像，新增指针表示仍在 Compat；见 A1。不是将全部 Compat 代码搬进镜像。 |
| 不搬 | VM 的 Common register/event/frame 转换、debug plan、trace；Compat 的 media/DIB/audio/timer/host callbacks。 | 前者是外部协议适配，后者是宿主能力；不能只因原始代码也有寄存器/声音/读盘同名函数而互换。 |

`video.c` 的字体读取虽是展示用途，读取的是原始 VGA planes、font bank 与
attribute-select，保留为 Compat 的机器读取边界合理。真正的 KVM frame 格式组装
已在 VM，未发现应整体下移到 Compat 的 Common 适配实现。
`v7_pointer.c` 是原始 paint_v7ptr/clear_v7ptr 宿主出口的像素合成：原树 stubs.c
仅把这两个函数指针指向 dummy，不能以原 stub 取代当前可见硬件指针。
`conapi.h` + graphics_console_compat 是原 renderer 的替代宿主出口，不是用户
cooked/raw Console owner；不得导入真实 NT Console API，绕开 Common UI/broker。

### 结论 C：新镜像候选及不采用理由

下面为原始文件物理行数；只读研究，不是导入批准或完整移植工作量估算。

| 原始路径 | 行数 | 现有替代及评估 |
| --- | ---: | --- |
| host/src/nt_fdisk.c | 760 | 当前 hdd_media.c 152 行；原版 NT raw disk 打开/控制/配置不等于 Lib direct/readonly/overlay。整引入至少多约 608 行再加适配；不推荐。 |
| host/src/nt_rflop.c | 2,036 | 当前 gfi_image.c 357 行；有 NT physical floppy handle、IOCTL、装盘检测。update_chrn 是明确同源算法（原 UTINY、当前 unsigned int，不宣称溢出语义完全等价）；仅复用该小段不值得引入约 1,679 行差额及 NT 依赖。FLA/GFI/DMA 已是原版，不另造控制器。 |
| host/src/nt_com.c | 2,206 | 当前 serial.c 234 行；原版串口驱动、OVERLAPPED/线程/NTVDM 依赖，对应的是物理设备，不是当前有界虚拟输出 endpoint。约 1,972 行差额，拒绝为减少 Compat 数字而扩大系统。 |
| host/src/nt_lpt.c | 698 | 当前 parallel.c 213 行承接原 buffering/status/lifecycle，原版含打印设备配置和 IOCTL/direct access。约 485 行差额；不能整文件原样替代当前同步文件 sink。 |
| base/bios/virtual.c | 844 | mouse_instance.c 32 行提供单实例 NIDDB；原版是 INSIGNIA.386 协作的多 Windows VM 虚拟化、callbacks/instance tables。引入不是等价去重，不推荐。 |
| base/bios/bios.c | 887 | 当前 device_bop.c 103 行 + platform BIOS table 负责已选固件服务注册。原表包含 HFX、虚拟化、DOS/产品服务；整表替换改变可达服务。保留有限注册和 D6/C4 BOP 原语义。 |
| host/src/copy_fnc.c | 195 | 可替代 platform 的 memfill/fwd_word_fill/memset4（约 25 行），但原版有 unsigned-int 指针对齐、NT RtlFill 与字节序路径，还带不用的 copy 入口。需 x64 修补且净增；不推荐。 |
| host/src/nt_unix.c | 459 | 仅为 host_memset 等小宿主合同引入整文件，会带其他 NT host 行为；不推荐。 |
| base/support/xt.c | 652 | effective_addr 的选择受 CPU_30_STYLE/CPU_40_STYLE/CCPU 宏约束；当前 CCPU 并无可直接链接的等价入口，不能以同名为由删 facade 的窄适配。descriptor 解码已直接调用原 read_descriptor_linear。 |
| host/inc/mips/prod/pigreg_c.h | 71 | 仅一字段宽度差异，但当前 PIG 未选中；没有现在引入的价值。 |

原 nt_keycd/nt_sound 已由 S4/S5 收敛为单份原始表/状态机，不能再把它们当作
449/222 行重复分支建议删除。原字体 offset 表在 video/ega_vide 也存在，但它们
是函数内表，给外层导出新接口只为去掉 8 个常量得不偿失。

### 有限文件覆盖

以下路径相对各自 src 根。每个组的头与实现一起检查；A/B/C 对应上述处置，
“保留”仅为本次职责/复用结论，不承诺无任何潜在运行缺陷。

| 根 | 文件（共 48） | 调用/所有权证明及处置 |
| --- | --- | --- |
| vm | driver.c, driver.h, vm_interface.h | App composition 经 public API；Common 回调；测试 non-owning wrapper。B 的 backend/宽度候选，其余保留。 |
| vm | input.c, input.h | KVM neutral event → 原 KeyMsgToKeyCode → machine key；无重复 matcher，保留。 |
| vm | debug.c, debug.h | Common debug 请求及原 CCPU 观察 hook；单 executor/TLS plan，保留，B 的 memory 边界例外。 |
| vm | trace.c, trace.h | 诊断 trace 使用 storage，不是原 host trace_file 的 CPU 输出副本；保留。 |
| compat | machine.c, machine.h | VM/产品测试消费，B backend 迁移候选、A 字段/单字体/路径去重。 |
| compat | platform.c, platform.h | 原 host 合同、定时/HLT、ROM resources、config、executor wake；保留。C utility 引入不划算。 |
| compat | memory.c | 原 SAS host allocation/总线读写与 VM debug；B 拆 debug 请求职责，不能统一为 memcpy；A2 删除未接线 XMS helper。 |
| compat | keyboard.c, input.h | 原 host_key、原 keycode table；A 无调用 reset/重复 dispatch；保留 stale output 修复。 |
| compat | audio.c, audio.h | 原 LazyBeep sink + VM start/destroy；保留，B 可接收 GetPerfCounter。 |
| compat | gfi_image.c | 原 gfi_function_table 绑定，DMA/媒体后端；C 比较后保留。 |
| compat | hdd_media.c, hdd_media.h | 原 fdisk callback + config attachment，A 局部范围检查去重，C 不导入 NT endpoint。 |
| compat | serial.c, parallel.c | 原 UART/LPT callbacks，配置仅由 machine；C 比较后保留，勿合并设备状态。 |
| compat | device_bop.c, edl_fast_bop.c | 原 BIOS dispatch/有限服务/未支持 fast-BOP 明确退出；C 保留。 |
| compat | mouse_instance.c | 原 mouse_io NIDDB provider；C 保留单实例合同。 |
| compat | dib_surface.c, dib_surface.h | 原 renderer 输出 buffer/palette/dirty，VM 借用复制；A 删除无消费者入口，实际所有权保留。 |
| compat | conapi.h, graphics_console_compat.c | 原 NT renderer API 到独立 DIB 的窄替代，不触碰实际 monitor Console；保留。 |
| compat | video.c | 原 stream stubs/原字体读取/renderer init；保留，A 去测试单字体壳。 |
| compat | v7_pointer.c | 原 V7 host callback 当前真实像素实现，不与 guest InPort 或 KVM 鼠标重复；保留。 |
| compat | ccpu/abi.h, ccpu/facade.c | 声明及历史 helper ABI，C 对照 xt/cpu 后保留；不是另一 CPU。 |
| compat | ccpu/lifecycle.c, ccpu/lifecycle.h | 原 CCPU 嵌套执行退出和 interrupt-map 接口，单出口；保留。 |
| compat | ccpu/legacy/gdpvar.h, ccpu/legacy/sas4gen.h, ccpu/legacy/PigReg_c.h | 完整原始 diff/include 分支核查；A1/A3。 |
| compat | cvidc/gdp_state.c, cvidc/gdp_state.h, cvidc/gdp_slots.h, cvidc/gdp_rule_access.h | 34 规则模式证明及 selected GDP 宏；native-width 存储和 slot owner 保留，不恢复四字节指针。 |
| compat | bios/host_def.h, cmos/port.h, system/error.h, keymouse/cpu4.h | CMake 单文件 -iquote/host callback/原声明选择与 interrupt-map 接口；保留，不能按包装数量机械删。 |
| compat | status.h | 仅 obsolete shutdown smoke，A3。 |

### 建议实施顺序与验收（尚未准入）

1. 删除已无消费者入口/测试旧壳，局部去重；不改镜像语义。
2. GDP/SAS 原始声明唯一化：先给出精确镜像 diff 代价，再决定 SAS 槽位方案；
   双宽度预处理/布局/视频启动等价，不引入生成源码或另一套 include overlay。
3. 若用户批准边界收紧，再将 backend/debug 请求编排归 VM；原 host endpoints
   留 Compat，测试调用点一并迁移；生命周期顺序、run/reset/wake 和单 executor 不变。
4. 独立验证 graphics_visible_width 旧补偿，模式/dirty 矩阵证明后删，不与搬迁混改。

每个实施项应有独立双宽度构建/全测和实际 commit 审核。此报告没有删除任何
源码，没有新 EXE；S6 固定 EXE 保持原哈希。不引入 Lib/Common 改动，不改变
Queue；候选保留在本报告供 T61 owner 决策，不假称已修复或全部可无风险删除。

### S7 文档交付验证

文档治理检查（指定 SOFTPC_SOURCE_DIR）与 git diff --check 通过。
src、test、CMakeLists.txt、assets 相对审计基线零改动；两份固定 EXE
保持上方 S6 SHA256。本次不重跑构建或设备测试，不把 S6 测试冒称为新验证。
T61 保持开放，实施候选等待 owner 决策。

## S8：无消费者支持入口与局部重复清理

Owner 随后批准拆解与实施；基线 da32558。有限集合为 S7 A2 的六个函数与
A4 的 keyboard dispatch、floppy path commit、HDD transfer validation。
其余 A3 测试旧壳、A1 头文件、B 归属/几何分别在后续步骤，不混入本项。

- 删除 dib_resize/旧 dib_set_palette、keyboard_reset、三个 softpc_xms_*；
  DIB 声明一起删除，memory.c 不再需要 string.h。实际 bind、palette_entries、
  原始 reset、8042 stale byte 清理、SAS bus read/write 均保持。
- scancode 查表结果为原始无符号 key number，统一调用现有 keyboard_key；
  零映射仍拒绝，make/break 的原始 host_key_up/down 调用不变。
- set_floppy 仅在 hardware_initialized 时 attach，失败仍不提交 path；
  初始化前与初始化后的成功分支共用原有一次 path/options 更新。
- HDD 读写共用本文件 static 范围验证；原整数类型、算式、短路顺序和 storage
  读写调用保留。不借去重修改介质大小、读写权限或错误语义。

同类扫描：rg 搜索全部 src/test/tools/CMakeLists 的六个符号，修改前仅
定义/声明及 XMS 岛内互调，修改后零命中；两宽度 CMAKE_NM 指定工具检查
libsoftpc-machine.a，六符号均不存在。现有实际绑定和 palette-only dirty
路径不是死代码；serial/parallel 等独立设备状态不合并。没有新增共享辅助层。

git diff da32558 --numstat -- src test：六个生产路径 +20/-130，净 -110；
测试源码 0 改动。复用现有 machine、dual-media、partition、FDC、keycode、
VGA frame、runtime/restart/input continuation 测试，不删除或弱化旧断言。
镜像与四个共享 corpus 零改动，原始镜像差异统计保持 S6 值。
未创建新诊断目录或媒体；测试自有临时镜像由原测试清理，其他 build 保留。

双宽度 tests-x64/tests-x86 构建成功，现存原始头/Compat 编译警告仍可见，
不宣称 warning-free。串行完整 test-x64 98/98（88.82s）、test-x86 98/98
（74.47s），无失败；文档治理与 diff-check 通过。固定包 SHA256：
- x86 `9B884716F7ACC4FF41826723D94BE8E70CA342617473E974467C871EA023DBB5`
- x64 `8050D3EFFB37DA892F3634D8CCC9991B4F688781B9094996892317FEE66E8B44`

上述为自动证据，不代替用户 GUI/RDP/声音体验验收。

## S9 实施前审计

基线 52b6ceb。无搬迁；六个生产文件：删除 status.h（18 行）、未选中
PIG 头（71 行），machine.h 删除 presentation 字段/enum 和单字体声明，
machine.c/video.c/platform.h 删除单字体包装/声明；预计净减约 120–130 行。
镜像 diff 预计增减 0；不新增外部实现，不改 Lib/Common。
约 20 个产品测试/诊断文件仅移除旧 presentation 初始化；VGA 测试直接调用
已有双字体入口。presentation_shutdown_smoke 改为真实 app_composition_run，
仅模拟 UI 输入与输出以验证正常退出、Console/KVM 故障返回及 UI 销毁。
预计测试净增 40–70 行；不再用已无生产调用的 inline _Exit 假装覆盖真实路径。
读取当前 Common 代码确认故障语义是 session 返回失败，由 App 有序清理，
不是旧 status helper 的立即终止。共享 KVM join-failure 独立测试保持不变。
owner 的 console_control=1 INI 改动保留原样并随任务提交，不归入代码统计。

### S9 实际交付

基于 52b6ceb 的 `git diff --numstat -- src test`：六个生产路径 +0/-124，
净减 124；20 个产品测试/门禁路径 +134/-99，净增 35。无文件搬迁，
镜像及四个共享 corpus 零改动。生产符合预估，测试低于预估是因为合并了
VGA 重复调用，并移除了多处不再存在的字段初始化，而不是削弱断言。
全部旧 status/单字体/presentation 符号消费者扫描归零；PIG 条件未被构建选中。
退出测试改用真实 App composition/Session/worker，UI fake 仅注入 exit、
Console failure、KVM delivery failure，核对返回和一次 UI 销毁；最小空盘由
测试自身创建并删除，不访问用户媒体。VGA 保留字体内容及双字体检查。
静态门禁同步删除旧 helper 特例，禁止 App/Compat 绕开 Common UI 销毁 KVM。

验证期间修正三处测试接线遗漏：command-provider 仍读取已删字段导致编译
失败；退出测试缺少 VM 创建必需的最小介质；误用 quit 而非产品 exit 命令。
均为本次测试迁移问题，修正后两宽度完整测试全部通过。
tests-x64/tests-x86 构建通过；test-x64 98/98（85.73s），test-x86 98/98
（70.71s）。原有构建警告未作无关修改。diff-check、文档门禁通过。
固定 EXE SHA256：
- x86 `7F0CD58C59C345D669C382B750DE7F098A7C50A9CB6B0127352257709DE1428F`
- x64 `D0A87CD7B4C25677A54950E7CDEF1FB6DFF84805CAC30457B658A9966BD8B6A4`

自动证据不替代人工 GUI 验收。仅删除本 S 的三份临时构建/测试日志；保留
已有构建树，owner INI 原样提交。

## S10 实施前审计

基线 754d226（S9 交付 1b43329）。无文件/功能搬迁；删除 Compat legacy 的
gdpvar.h 702 行和 sas4gen.h 881 行，复用已保留 C-VID 原头。预计生产净减
1580–1590 行（另有 CMake 四处 include 路径删除）；测试预计增加小型静态
约束，不改变共享测试。镜像不增加 ABI 槽：sascdef.c 三个零扩展槽无调用者，
恢复原始结尾可消除该文件全部 +4/-1 差异；cpu4gen.h/ev_glue.c 只调整已有
include 的精确选择，不新增替代头或改变全局 include 顺序。

全树 sas_touch/VirtualiseInstruction/IsPageInstanceData 的 C 实现命中仅为
sascdef 的三个空初始化；不是被其他目标使用的函数表扩展。GDP 两副本仅末尾
额外 universe/trace/size 宏不同；native-width gdp_slots 覆盖实际访问，必须
比较两宽度预处理结果后才能认定等价。CCPU vglob 的本目录原头仍保留，
不能误删不同历史布局。GDP_SIZE/GDP_PTR/SET_GLOBAL_CurrentUniverse 无代码
调用者；保留现有 gdp_slots 和 gdp_state 的实际宽度转换，不以净减行数撤销。
临时预处理证据只写本 S 的 build/s10-proof，比较结论入本账后删除该目录。

### S10 实际交付

删除两个重复头（1583 行），CMake 删除四处 legacy include 路径；cpu4gen
明确选择已保留 C-VID 原头，ev_glue 恢复原始本目录 include；gdp_slots 和
gdp_state 不变。sascdef 去掉三个空扩展槽，文件 SHA256 与 OpenNT 相同：
`84EE9572F45AD66AD2A23A9DCA01407E6E0D4FC25FDD2474A1BDE8A53CBE8474`。
没有新镜像文件、结构槽或 ABI 适配层，没有功能搬迁。

双宽度生产参数预处理 ev_glue/vglob/c_main/sascdef：前两者完整展开文本
逐字节相同；后两者只删除三组未使用 SAS 类型/字段、两个未使用声明及
三个零初始化。GLOBAL_* 展开均相同；只有无消费者的 GDP_SIZE/GDP_PTR/
SET_GLOBAL_CurrentUniverse 定义减少/恢复。vglob 本目录历史 GDP 不变。
252 个当前机器翻译单元的依赖文件核对：57 个选择 C-VID GDP、1 个选择
CCPU 本目录 GDP，54 个选择同一个原始 SAS。旧构建目录里的 src/host 残留
依赖文件不算当前编译输入。SasSetPointers 只有原始 sas_init 调用，按同一个
struct SasVector 大小复制 cSasPtrs；不存在外部二进制 ABI 消费者。

`git diff 754d226 --numstat -- src CMakeLists.txt test`：五个生产源码路径
+3/-1589，净 -1586；构建 -4，总净 -1590，符合估算；测试门禁 +8/-0。
新增门禁拒绝 Compat GDP/SAS 副本和 legacy include 路径，既有视频/内存
测试不减弱。Lib/Common 与共享测试零改动。原始镜像最终复算：498 个保留
文件，404 一致、94 不同；+23137/-22334、5131 区块。较 S9 减少 5 行
增删差异、1 个区块、1 个不同文件；不是把副本行数算成镜像 diff 减少。

双宽度构建通过，全套 x86 98/98（78.70s）、x64 98/98（82.30s）。
预处理诊断脚本初版未识别 CMake UNINITIALIZED compiler cache、参数组合
有误，修正后完成比较；没有生产测试失败。最终仅恢复原始 include 注释
后再次构建两宽度，行为 token 不变。固定 EXE SHA256：
- x86 `8A484AC12F2D2F106D6E87665AE5F0A96E9E7B5F308EC8EEB16C699486736F23`
- x64 `72FA31AFC1AA420B0417BA11E7026E3A52C174CE99DD1AB45759936BB3BC7AD5`

测试自有媒体自行清理；本 S 预处理目录/脚本及日志在记录后删除，既有
build 树保留；INI 未修改。自动验证不等于用户 GUI 验收。

## S11 实施前审计

基线 f1ed16e（S10 实现 e730f43）。git mv machine.c 480 行、machine.h 126 行
从 Compat 到 VM；约 32 行 debugger-specific 预检从 Compat memory.c 移入
VM 的私有内存适配实现，避免向普通 debug 命令文件引入原始 CPU 宏。搬迁
不算代码减少。原始 host_sas 分配、SAS 物理总线读写、媒体端点留在 Compat。
预计额外生产净减 10–35 行，来自重复媒体枚举和三处等价转换；新私有实现
所需头/声明应小于删除量。构建/门禁/测试 include 更新另计，镜像 diff 为 0。

现存 storage medium enum 与 softpc_media_mode 数值完全一致（DIRECT=0、
READONLY=1、OVERLAY=2），因此复用现有类型不改变默认初始化。Compat
platform.h 改为依赖该 storage 契约，移除所有 machine.h 反向入口。调试
预检通过原始 c_sas_memory_size 查询与 host_sas_init 相同的 RAM size，
仍先验证全部 32 字节再访问，保留分页/A20/ROM/C-VID 规则和失败原子性。
初始化/reset/run/destroy 语句不重写，不借搬迁改变产品流程。预计修复约
30 个直接头文件消费者并增加退役路径约束，复用既有完整 debug/media/restart
测试，不修改共享 suite。实际增减与额外发现完成后对照。

### S11 实际交付

machine.c/.h 以 git mv 搬迁 606 行；backend 函数体仅更换 include 路径和
等值媒体枚举名称，完整文本归一化比较一致。Debugger 30 行预检从 Compat
移到 VM 私有 debug_memory.c（含必要头共 35 行），复用原始 RAM 大小查询，
不增加转发入口。Compat 保留内存分配/总线、媒体和原始 host 回调；不引用 VM。
删除重复 media enum 及三处模式转换，VM 配置直接采用已有 Storage 契约。

相对 f1ed16e，13 个生产路径 +67/-78，净 -11（606 行搬迁不计删除）；
22 个测试路径 +34/-32，净 +2；CMake +8/-2，净 +6。符合生产净减 10–35
行的估算。镜像、Lib/Common 和共享测试无差异；镜像统计仍为 498/404/94，
+23137/-22334、5131 区块。架构文档和边界负例使用实际保留路径。

首次构建暴露 platform_failure_smoke 依赖 platform.h 间接带入机器类型，
补显式 VM include 后两宽度构建成功。初次 x64 测试启动时尚有该旧测试二进制，
其通过结果不算最终证明。重建后完整重跑：x64 98/98（58.53s），x86 98/98
（75.29s）；debug 原子性、重启、输入续接、媒体和边界负例均包含在全套内。
git diff --check 通过。固定 EXE SHA256：
- x86 `01787C3FA5434BF4AB4DFDA3ADF571DFF6F7067C5BC71A690559A97FCF733B2B`
- x64 `BC36A93D5EF3698DEC5D600F9B52FD445FC253545DB324ECF85D27CB16F41527`

INI/media 未修改；记录后删除本 S 自有日志，保留既有构建树。没有新增原始
文件或第二套初始化路径；自动测试不替代 owner 手动体验验收。

## S12 实施前审计

基线 d58510f / S11 实现 64a7668。VM driver 有三项图形尺寸缓存，仅用于
从满高左半幅 dirty 推断可见宽度；镜像 nt_graph 已从原始 V7 表创建正确
DIB。先在既有 VGA 测试添加 60h–69h、标准 VGA、半幅 dirty 和切换矩阵，
比较真实 DIB 与 driver 复制帧，再决定删除。预计生产净减 15–25 行，测试
增加约 80–120 行；无文件搬迁、新对象或公共 ABI 变化。

nt_sound 的四行 GetPerfCounter 函数体移入既有 Compat audio，实现仍为
GetTickCount()*10，保留原始 ULONG 回绕及单位。镜像恢复唯一 IMPORT 声明，
预计减少五行新增差异；状态测试改为注入同名原始 host clock。不改变原始
PPI/Timer2 状态。Lib/Common/shared tests 均保持不变。若图形等价证明失败，
记录精确模式并保留必要路径，不能用新启发式代替原有推断。

### S12 实施与故障复现

修改前测试先跑完整帧：60h–69h、12h/13h、67h→03h→60h 转换全部通过。
第二轮只改 dirty 为满高左半幅，60h 立即复现 DIB 752x410、VM frame
376x410。证明 dirty 推断不只是重复，还可把正确原始几何裁半。删除三个
缓存字段和全部半幅推断后，相同矩阵检查左右半幅、完整尺寸/像素、无新
dirty 时不发布；x64 初轮全套中视频测试已通过。原始画家/模式表未修改。

GetPerfCounter 原体四行移入既有 audio.c；镜像恢复 IMPORT，无新转发层。
原始 nt_sound 差异由 +64/-0 降为 +59/-0。三生产路径 +12/-28，净 -16，
符合预估；两个测试路径 +70/-0，比预估更小；无构建/共享代码变动。

初轮 x64 全套 97/98（84.45s）：声音测试错误移除了 GetTickCount 替身，
而原始 PulsePpi 仍直接调用它，导致伪时钟和实时钟混用。恢复旧替身并添加
原始 host GetPerfCounter 替身后定向 1/1 通过。生产状态机没有改动。

最终双宽度构建成功；完整复测 x64 98/98（56.98s）、x86 98/98（72.78s）。
同类扫描确认 VM 不再有 graphics_source/visible_width 缓存；生产
GetPerfCounter 只在 Compat 定义，镜像两处原调用不变。镜像统计相比 S11
仅少五行新增差异；全部 retained-file 总数由 S13 复算。git diff --check
和文档治理通过。EXE SHA256：
- x86 `A8E9B403DC390DF1C7770B1ABF5FAD1ABA8DF59153BB0510CB2999EC52821E3E`
- x64 `D974CA86034D85ED60BE284EB7B763C6266B619ED93CA1630EA1027644E14610`

不修改用户 INI/media；完成后的自有诊断/构建/测试日志删除，保留既有构建树。

## S13 实施前审计

基线 882c705 / 实现 e2ef91f；覆盖 S7 的 48 个原 VM/Compat 文件、全部 498
保留镜像文件、A/B/C 所有候选及六个职责方向。预期生产/测试代码零改动、
无搬迁，文档按实际证据收敛；不得用“没有新发现”替代逐项处置证明。比较
S7 da32558 到最终提交的净增减，将搬迁和镜像原始 diff 分开计算。最终双宽度
全套验证后，仍不擅自关闭等待 owner 手测的 T61。

### S13 最终归属复核

复算使用既有 Audit-MirrorDiff.ps1，显式传 RepositoryRoot/OriginalRoot；
498 个文件逐一哈希及原始 Git diff，404 同字节、94 不同、无无来源文件；
650 个未选入路径不变。raw 和 ignore-space-at-eol 两口径此时均为
+23132/-22334、5131 区块。34 个 C-VID 规则逆模式比较 34/34、例外 0。
OpenNT 仍为原冻结版本、工作树干净，无外部写入或新源码导入。

审计脚本初次使用 PowerShell 5 未显式传 RepositoryRoot，默认 PSScriptRoot
求值为空；补参数后成功。临时计数脚本受 CRLF warning 的 Stop 策略影响，
改 safecrlf=false 后完成；既有正式脚本作为最终权威。发现 S12 两个 LF 行，
仅将 nt_sound 工作文件规范回原 CRLF，Git 文本 diff 为零；复算 raw 与辅助
内容口径一致，未隐藏格式差异。临时脚本/JSON/日志均不进入构建或提交。

S7 后仅四个镜像文件改变：cpu4gen +15/-14（明确原始头选择），ev_glue
+11/-8（恢复本目录原头），sascdef 恢复同字节，nt_sound +59/-0（时钟归
Compat）。其余 91 个不同文件沿用 S6/S1 已逐 hunk 的原因与处置；本次再次
计算每个文件 hash/diff，未发现额外变化。必要指针宽度、CPU/debug/HLT、
BIOS/device/FPU/renderer 修复继续保留，D6 不变。

#### S7 候选闭环

| 冻结项 | 最终处置和实际证明 |
| --- | --- |
| A1 GDP/SAS 大副本 | S10 删除 1583 行重复头；252 TU 依赖核对、双宽度预处理及原 SAS vector；native-width GDP support 留 Compat。 |
| A2 六个无消费者 helper | S8 连同声明删除；全树旧符号无生产/测试命中，媒体/输入/视频回归保留。 |
| A3 status、presentation 字段、单字体壳、PIG | S9 全删；shutdown 测试改真实 App/Common 生命周期；字体测试走生产双字体；不导入未选中 PIG。 |
| A4 本地重复 | S8 合并 scan dispatch、floppy path commit、HDD 范围验证；serial/parallel 与 RGB 小片段因不同边界保留，无新工具层。 |
| B Compat→VM backend/debug | S11 git mv + 私有预检转移，函数体归一化相等，Debug 内存原子性/重启/媒体验证；Compat 无 VM/Common include 或产品函数调用。 |
| B VM geometry | S12 原模式与局部 dirty 证明后删除缓存/推断；尺寸唯一来源为原 renderer 建立的 DIB。 |
| B 镜像 host clock | S12 实现移至 audio；GetPerfCounter 唯一生产定义，原调用/单位/回绕不变。 |
| B 其余双向归属 | 原 CCPU safe-points 是不同执行时机；保持 hook，实际 host 行为在 Compat、debug plan 在 VM。字体/V7 指针为原 host 合同，不搬为产品策略。 |
| C 十个原文件候选 | 保留 S7 原表逐项拒绝结论；当前 endpoint 不等价 NT raw device/多 VM 服务，整引入净增并改变能力。已有 nt_keycd/nt_sound 状态直接复用，无私有副本。 |

#### 全部文件归属（45 个现存文件，原 48 个的去向全部映射）

| Owner | 现存文件 | 符号/调用边界与保留理由 |
| --- | --- | --- |
| VM | machine.c/.h | 原 Compat 两文件迁入；配置、初始化/reset/run/destroy；调用原设备初始化，不再实现设备状态。 |
| VM | driver.c/.h、vm_interface.h | App 唯一 public 组装入口、Common copied callbacks；non-owning wrapper 仅内部测试；无尺寸推断。 |
| VM | input.c/.h | KVM→原 keyboard/mouse 协议；原键盘表复用，不含第二 matcher。 |
| VM | debug.c/.h、debug_memory.c | Common debug 请求/计划及原 CPU 观察回调，32-byte preflight；原 SAS 完成总线访问。 |
| VM | trace.c/.h | 可选诊断记录，不替代原 CPU trace 或控制流程。 |
| Compat | platform.c/.h | 原 timer/HLT/wake/ROM/config host 合同；引用配置事实而不持有 VM backend。 |
| Compat | memory.c | 原 SAS 分配与物理总线访问；无 debugger/XMS 私有服务。 |
| Compat | keyboard.c、input.h | 原 host_key 与 scan 表出口、stale 8042 清理；无未用 reset。 |
| Compat | audio.c/.h | 原声音输出与 host clock；无 PPI/Timer2 状态复制。 |
| Compat | gfi_image.c、hdd_media.c/.h | 原 FLA/GFI/DMA/fdisk 的 Lib media endpoint；不是第二控制器。 |
| Compat | serial.c、parallel.c | 原 UART/LPT 的独立 host endpoint，资源生命周期不同，不合并为泛型壳。 |
| Compat | device_bop.c、edl_fast_bop.c | 既有固件服务注册和不支持出口，保留 D6/C4 原语义。 |
| Compat | mouse_instance.c | 原 NIDDB 单实例 host 合同，非多 VM 虚拟化替代。 |
| Compat | dib_surface.c/.h、conapi.h、graphics_console_compat.c | 原 NT renderer 的 detached buffer/palette/dirty 合同，不是实际 cooked/raw console owner。 |
| Compat | video.c、v7_pointer.c | 原字体读取与硬件指针像素 host callback；KVM frame 组装在 VM。 |
| Compat | ccpu/abi.h、facade.c、lifecycle.c/.h | 原 CCPU 窄 ABI、嵌套模拟退出、interrupt-map 接口；不含产品生命周期策略。 |
| Compat | cvidc/gdp_state.c/.h、gdp_slots.h、gdp_rule_access.h | native-width 存储与原固定 offset 映射，34 规则证明；不能恢复四字节指针或删除为“wrapper”。 |
| Compat | bios/host_def.h、cmos/port.h、system/error.h、keymouse/cpu4.h | 原合同的局部选择/声明适配；CMake 单 TU 选择，不扩为通用影子头。 |
| 已删除 | status.h、ccpu/legacy/{PigReg_c.h,gdpvar.h,sas4gen.h} | 原 48 减四个文件，加 debug_memory.c 得 45；machine 两文件仅换 owner，不计删除。 |

直接 include 和原符号消费者扫描与 product_boundary 相符，实际 CMake 将
全部六个 VM C 文件只交 softpc-vm；Compat 及原 OBJECT 组保留唯一来源。
静态负例验证 App 越界、Compat→VM/Common、重复/遗漏 target source；不能
仅凭文件名后缀通过。未查到旧 helper/enum/geometry cache/debug_memory 名称
的生产路径。保留合同的原回调表注册和原符号链接由全目标构建与设备测试验证。

相对 S7 da32558：26 生产路径 +102/-1949，净 -1847；24 测试路径
+246/-131，净 +115；CMake +8/-6，净 +2。VM 12 文件/1501 行，Compat
33 文件/4866 行，合计 6367 行；比 S7 8206 行少 1839，另有镜像净少 8 行。
606 行 backend 搬迁不算减少。S13 自身生产/测试/构建 Git 内容零变化，符合
预估；只有审计文档。Lib/Common/test/lib/test/common 相对 S7 零变化，媒体
零变化。INI 唯一差异是 S9 原样提交的 owner console_control=0→1。

最终重建两宽度，固定 EXE 与 S12 hash 相同；完整 x64 98/98（56.65s）、
x86 98/98（58.31s）。结果包括真实 restart/BIOS、debug、媒体、VGA、声音、
源/构建负例和全部 shared gates；不是仅以窄单测替代全套。待实际 P 提交
后再做 coordinator 审计收口。原 keyboard 越界 TODO 与三个 Queue 项仍是
独立已记录范围，不声称本次修复；没有将本轮未完成项转移到那里。

### T63 S6 P9 镜像增量

`base/comms/com.c` 与 `base/comms/printer.c` 各新增一个局部
`DIVERGENCE(MVDM-*-SNAPSHOT-001)` port-ABI hook。它们只把既有 UART/LPT
寄存器及已存在的延迟 callback 映射为 Compat 的固定宽度 archive 值；不改变
端口协议、队列时序或 host endpoint 策略。虚拟 host buffer 属 Compat，配置的
输出文件在 Compat capture 处明确拒绝，因此没有路径、`FILE`、native handle 或
callback 地址跨越 archive 边界。

### T71 S10 文本目标跨度修正

Owner 明确批准原始 host/src/nt_cga.c 的通用复制布局修正：整体复制要求
可见 80 列且源跨度也是 80 格；原有逐行路径按 offset_per_line/2 推进源，
目标仍固定 80 格。新增/删除为 +3/-2（两行逻辑替换及一行原因注释）。
不增加条件编译、Compat 补偿、设备状态或产品特判。原始 VGA 更新器逐行
计算源地址；可见列数与显存跨度独立。实际 nt_text 内存矩阵覆盖两种列数、
源跨度、部分更新、非零目标行及多行；不宣称这是某次 Win3.1 花屏的根因。
证据归属 [S10 简报](../../../history/M9-T71-mode-transition-regression-proposal.md)。

### T63 S9 P9 视频快照 receiver 修正

`base/video/vga_prts.c` 的既有 snapshot hook 增量为 +16/-6：保存原始
INB 路径实际使用的 plane/read/bit mask 和 DAC pixel mask，恢复 V7 扩展
enable latch（不是 EA/AE 端口命令），并使零值寄存器 replay 前的 C-VID
派生状态与清零后的寄存器一致。不改变普通端口处理器、鼠标协议或原始
执行路径；必须在此处访问原始私有寄存器，Compat 仍拥有 archive 编排。
实际 Win3.1 恢复后输入及四种显存写模式的验证见
[S9 P9 记录](../../../history/M9-T63-machine-snapshots.md)。

### T88 S4 CHAIN2 标记契约

Owner 批准单路径 dirty-only 修复。sevid016--020 的 28 处原内联 CGA
记账替换为既有 selected marker ABI，删除仅属于旧比较区块的 56 个标签及
局部 wrapper；参数保存、显存写入和绘制算法保留。ev_glue 仅转换 CHAIN2
CPU 字节到 plane 字节，复用原 Unchained marker 的 bitmap、signed bounds
与 bank 记账；gfx_updt 在原 EGA/CHAIN2 选择入口接通它。局部标识为
DIVERGENCE(T88-CHAIN2-DIRTY)，不增加 standalone 行为分支或公共接口。

七份生产文件本 S 增量 +332/-1113，净 -781；相对 OpenNT 的完整增删合计
由 5986 变成 7039，增加 1053，不能把减少代码量冒充减少镜像 diff。
逐文件前后数量、全部规则编号和验证边界见
[S4 ledger](../../../history/M9-T88-win31-file-manager-vga-width-transition.md#s4-implementation-and-source-accounting)。
探索性旧 compound writer 崩溃另列 TODO，不宣称已修复这些未验证的旧算法。

### T88 S6 CHAIN2 续接作用域修复

上述 S4 的暂留项现由 T88 S6 接管，不再是 TODO。Owner 在逐项诊断后明确
批准扩大镜像 diff：只将 sevid000/001/016--020 的 48 个同过程 L_* 尾调用
改为局部 goto，保持当前 activation 的 CopyLocalIUH/CopyLocalFPH。
真实 S_* 过程调用、既有包装函数、显存读写及 dirty 算法保持原样；标记
为同行 `T88: keep this activation's saved locals.`，没有新 ABI 或分流。

相对 S6 诊断基线 21220ac1，生产为七文件 +48/-96，净 -48。按 Git
默认文本对比并忽略 CR 行尾，这七文件相对原始 OpenNT 的账目如下；
前置临时副本的 blob 已逐一与 21220ac1 对应原文件核对一致。

| 文件 | 修前新增/删除 | 修后新增/删除 | 增删合计变化 |
| --- | --- | --- | ---: |
| sevid000.c | 476/475 | 482/487 | +18 |
| sevid001.c | 451/450 | 455/458 | +12 |
| sevid016.c | 652/711 | 654/715 | +6 |
| sevid017.c | 468/634 | 475/648 | +21 |
| sevid018.c | 494/654 | 501/668 | +21 |
| sevid019.c | 664/1051 | 680/1083 | +48 |
| sevid020.c | 632/678 | 638/690 | +18 |
| 合计 | 3837/4653 | 3885/4749 | +144 |

原始镜像 diff 增删合计 8490→8634；代码净减少不能解释成减少了镜像 diff。
48 项源代码和运行证明、常设回归及验收边界由
[S6 记录](../../../history/M9-T88-win31-file-manager-vga-width-transition.md#s6-per-site-qualified-result-and-minimal-proposed-diff)
承接。不扩展修复其他生成规则家族，也不宣称所有 legacy compound
入口的算法或生产可达性已经完整认证。

## T98 S6 text decoration refresh

`base/video/vga_prts.c` adds four lines at CRTC 0x14: a changed underline
scanline requests the existing `screen_refresh_required()` before storing the
derived value. The original EGA path already requests this refresh. No register
formula, drawing path, condition ordering or source-subset selection changes.
This is +4/-0 relative to S6 admission and four additional local lines against
the selected XP subset. App VGA frame regression drives the actual port and
timer path; changing only the underline position must produce a new frame.
The current manifest records the changed local hash, preserving XP baseline
hashes and subset ranges. The separate cursor-off finding is deferred in TODO.

## T99 S10 VGA cursor-disable authority

Owner approves two local repair sites in `base/video/vga_prts.c`: always store
the unprotected CRTC 0A register byte, including disable-only writes, and honor
its off bit in the existing `do_new_cursor()` hidden branch. Remove the old
premature visibility selection and low-five-bit assignment guard. Both sites
have T99 S10 reason markers. Existing V7 protection, shape branches, dirty
notification, archive and host conversion remain unchanged; no alternate path
or state owner is added. The earlier cursor-off deferral above is now handled
here; the distinct end-row/wrap issue remains in TODO.

Relative to reviewed research 65afb9be, production is +5/-12, net -7. Against
the fixed XP necessary subset, this file changes from +221/-0 to +226/-12:
changed-line total 221 to 238 (+17), not a reduction in mirror difference.
The audit checks fixed raw XP identity, reconstructs the existing S5 XP
selection ranges and verifies subset hash 084da18a959a825d66ef900d60b212a9bcffffd3cea23da0607cbf561946b120
before Git default diff with CR line endings ignored. No source range is
excluded to hide local repairs. Only the local manifest hash changes.
The existing App VGA test owns real register/readback, font/protection/mode
and Driver frame proof; full qualification and limitations are recorded in
the [S10 proposal](../../../history/M9-T99-public-handoff-simplification-proposal.md#s10-research-two-site-cursor-disable-repair).

## T99 S11 unsupported SB-MIDI framing

Owner approves the displayed two-file minimum repair. `base/inc/sndblst.h`
adds the documented 36h constant beside its peers. `host/src/nt_sbdsp.c`
appends two values to the existing write-state enum and extends the existing
archive validator: 38h consumes one byte, UART 34h..37h consumes data until the
existing DSP reset. The local T99 S11 marker names this framing boundary.
Existing values 1..11, PCM/high-speed behavior, reset owner, archive layout,
MPU-401 parser and native output remain unchanged. SB-MIDI is still unsupported
for audible playback; readiness is not a command/playback acknowledgement.

Relative to b38ff693: production +24/-2, net +22; no additional path or state
variable. Only local hashes change in the current XP manifest. Reconstruct
the fixed XP necessary subsets using existing T93 S8 and S6 selection ranges,
verify raw/subset/before/after hashes, then compare LF-normalized bodies with
Git default diff:

- sndblst.h: +18/-15 before, +19/-15 after.
- nt_sbdsp.c: +835/-1462 before, +839/-1445 after.
- Combined: +853/-1477 -> +858/-1460; changed-line total 2330 -> 2318 (-12).

The admitted change itself contains 26 changed lines. A full historical diff
is not additive: matching/context can realign. With Git --diff-algorithm=minimal,
the same combined bodies count +772/-1396 -> +793/-1395 (2168 -> 2188, +20).
Neither number proves fewer semantic local patches; the earlier estimate of
an unconditional +26 in the historical diff was too strong. No selection range
is changed or excluded to improve these counts. The [S11 record](../../../history/M9-T99-public-handoff-simplification-proposal.md#s11-approved-implementation)
owns permanent port/IRQ/archive proof, full qualification and limitations.

## T99 S14 original VGA cursor shape

Owner approves the researched single-owner fix in vga_prts.c do_new_cursor.
VGA includes its ending scanline and hides reversed ranges; the prior EGA-like
zero/end/split branches are removed. S10 disable and V7 protection, original
host notifications, dirty tail, off-screen hiding and snapshot register replay
remain. The direct End>height test preserves the nonzero V7 full-block rule
without End-1 underflow. EGA/CGA and Lib's two-span schema are unchanged.
Source diff +6/-33, net -27; necessary-subset mirror diff +226/-12 becomes
+232/-45 (238 to 277 changed lines, +39). Fixed XP raw/subset identities and
selection ranges are unchanged; only the local manifest hash changes.
The [S14 proposal](../../../history/M9-T99-public-handoff-simplification-proposal.md#s14-approved-implementation)
owns hardware evidence, actual-port research and implementation qualification.

### T99 S30 P27 XP 诊断行号

对照固定 XP 原文，将 `vga_mode.c` 28 处、`reset.c` 9 处、
`ica.c` 10 处失准的 `#line` 修回原文位置；不改变条件、设备逻辑
或既有本地功能差异。实际映射见 P27 行号审计清单；双架构构建及每架构 186 项后台、8 项原生测试首轮通过。

### T99 S30 P28 XP 诊断行号

十个镜像文件中 61 处诊断行号按固定 XP 原文修正；不改变条件或
设备语义。具体行号与文件见 P28 对应清单。双架构构建及后台全量通过，x64 原生首轮通过，x86 原生一项首轮失败、整组重跑通过；具体见独立审查记录。

### T99 S30 P29 XP 诊断行号

十个镜像文件中 59 处诊断行号参照固定 XP 原文修正；不改变条件、
原有设备逻辑或 T88 CHAIN2 marker。清单和批次证据见 P29 审计记录；
双架构构建、后台测试通过，两架构原生组首轮各一项失败、整组重跑均通过；具体见独立审查记录。

### T99 S30 P30 XP 诊断行号

对十个镜像文件修正 28 处 XP 诊断行号，保留所有原有条件和设备
行为；另经原文上下文排除四处误报。具体映射见 P30 审计清单；
双架构构建及后台全量测试通过，两架构原生组首轮各有一项失败、完整重跑后均通过；具体见独立审查记录。

### T99 S30 P31 XP 诊断行号

十个镜像文件中修正 48 处 XP 诊断行号，包括两份非 UTF-8 源文件；
保留其原始非行号字节及 CRLF，不改变设备逻辑。具体映射与误报
排除见 P31 记录；双架构构建和完整测试通过，首轮超时与沙箱 Junction 拒绝及重跑结果见独立审查记录。

### T99 S30 P32 XP 诊断行号

十个镜像文件中 13 处诊断行号对齐固定 XP 原文，不改变条件或设备
逻辑。具体映射见 P32 清单；双架构构建及后台测试通过，x64 原生首轮一项失败、整组重跑通过，x86 原生首轮通过。

### T99 S30 P33 XP 诊断行号

七个镜像文件中修正 25 处行号，其中七处按 `vgaports.h` 的真实字节
换行定位。保留所有条件、设备功能和 ABI 本地差异；映射见 P33
清单。双架构构建及各 186 项后台和 8 项原生测试均首轮通过；
剩余行号候选及扫描局限见独立审查记录。

### T99 S30 P34 XP 诊断行号

十个镜像文件对齐 35 处诊断行号；保留现有设备修复和 ABI 差异，
其余源码字节不变。双架构后台全量及原生组通过，x86 原生固定顺序
三次发生 Console 附着失败、单项和随机顺序整组通过，原因未定位；
具体证据及剩余候选见独立审查记录。

### T99 S30 P35 XP 诊断行号

十个镜像文件各修正一处原版行号，保留所有原有分支与本地功能补丁；
上下文映射见 P35 清单。两架构后台全套和原生组均有通过记录；
x64 原生首轮 Console 附着失败及完整复验见独立审查记录。

### T99 S30 P36 XP 条件末尾诊断行号

十个镜像文件中修正 22 处条件结束后的原版行号，不改变条件和
功能；逐字节复核及映射见 P36 清单。双架构后台及原生测试首轮通过。
条件末尾复扫还有候选待核实，不能将其视为缺陷总数。

### T99 S30 P37 XP 条件末尾诊断行号

十个镜像文件修正 11 处诊断行号，保留原有条件结构和功能补丁；
已按原版相应分支和后续内容核对。双架构后台及原生测试首轮通过。

### T99 S30 P38 XP 条件末尾诊断行号

十个镜像文件修正 20 处行号；前后条件均以既有原版配对交叉核对，
保留所有原有条件及功能代码。双架构完整后台和原生测试首轮通过。

### T99 S30 P39 XP 条件末尾诊断行号

十个镜像文件修正 17 处诊断位置，保留已有功能和条件；鼠标代码
重复位置另按具体函数核实。双架构后台及原生组均有通过记录，
x86 原生首轮失败及完整复验见独立审查记录。

### T99 S30 P40 XP 条件末尾诊断行号

十个镜像文件修正 12 处原版行号，未改变条件与执行语义；双架构
后台和原生测试均有通过记录，x64 首轮原生失败与复验已登记。

### T99 S30 P41 XP 嵌套条件末尾诊断行号

十个镜像文件修正 13 处嵌套边界行号，考虑本地空行差异，不改变
原有条件或设备功能。双架构后台及原生组均有通过记录；两架构
原生首轮失败和复验见独立审查记录。

### T99 S30 P42 XP 原版续接诊断位置

十个镜像文件修正 27 处诊断行号，区分空行差异及 CCPU 文件尾，
不改变原有分支和功能。双架构后台与原生测试均首轮通过。

### T99 S30 P43 XP 文件尾和嵌套结束行号

十个镜像文件修正九处文件尾标记和一处头文件外层结束位置；
文件尾标记不改变可执行行为。双架构后台与原生测试首轮通过。

### T99 S30 P46 原版条件入口诊断位置

十个镜像文件修正 13 处条件入口行号；两架构构建及发布后，可加载
PE 内容与前一批一致，完整文件哈希不同。未重跑单元与集成测试；继承的构建脚本仍执行了两项 CTest 门禁，
与用户不跑测试的要求不符，后续必须移除。

### T99 S30 P47 条件指令行号与 P42 更正

十个镜像文件中修正九处行号、增加一处原版条件入口重定位；
另明确更正 P42 对 `nt_sbdsp.c` 外层 `#endif` 的错误定位。
双架构构建发布后可加载 PE 内容不变，按用户要求未运行测试。

### T99 S30 P48 条件入口重定位

五个镜像文件为六处原始条件增加诊断行号重定位，保留本地注释和
条件结构。双架构构建发布后可加载 PE 内容不变，按用户要求未跑测试。

### T99 S33 CHAIN2 plane-address repair

Pinned XP SP1 remains the comparison baseline. C-VID sevid000/001/016..020
retain odd/even plane-address spacing; ev_glue selected dirty ranges and
original BIOS scalar writes in egawrtm0/egwrtm12/video use the same units.
gvi/gfx_updt and nt_cga consume that layout in their existing scanout path.
No mode-transition VRAM conversion or public renderer workaround is added.
The changed raw plane representation requires the explicit snapshot format
identity outside the mirror. See the [S33 evidence](m9-t99-s33-windowed-dos-addressing.md).

### T99 S33 text BIOS caller aperture

The text-only BIOS read/write/scroll sites in video.c derive their aperture
start and limit from the caller's existing BDA mode table rather than the cache,
which retains the last physical mode-set value. Win31 virtual DOS can have
BDA mode 3 while the physical display remains graphics at A0000. Existing
SAS translation, direct writer selection and virtualized scroll checks remain.
This is not a Win31 branch or a second framebuffer. See the S33 evidence.

### T99 S36 CHAIN2 DWORD read composition

Owner-admitted semantic repair in sevid000.c, S_2089/S_2101: retain both
original WORD calls, advance the second guest address by two, and explicitly
combine the saved low WORD with the returned high WORD. Remove the dead
extraction into r20; no layout or ABI change. The independent odd-address
mode-1 test additionally requires S_2100's next physical group offsets to be
8/10 rather than 4/6, consistent with the already retained S33 A0 gap.
See [S36 evidence](m9-t99-s36-chain2-dword-read.md). No NTVDM64 patch copied.

### T99 S37 BIOS permissions, EOI and virtual text height

Owner-admitted original-semantic repairs, independently verified against pinned
XP SP1. ccpusas4.c: six BIOS SAS helpers request PG_U for CPL 3, not CPL 0-2.
slave_bs.c: D11 sends slave EOI to its command port, retaining the mask already
written to the data port. ega_vide.c: VGA V86 recalc_text reads this VM's VDE
and overflow through existing virtual I/O, restores the index, and retains V7
multiplier and existing rounding. EGA/non-V86 paths remain unchanged. No new
state, callback or alternate device implementation. See [S37 evidence](m9-t99-s37-original-device-audit.md).

S37 P2 additionally preserves the existing ROM fallback result width: the two
WORD returns use IU16 and the two DWORD returns use IU32 instead of IU8.
BYTE reads, mapping, ROM instructions and register save/restore are unchanged.
The same real-ROM fixture fails eight width cases before this four-line repair.

### T99 S38 Unchained DWORD address spacing

Owner-approved sevid000.c S_2097 correction: advance the second WORD call by
+2 guest bytes, not +8. Its callee performs plane scaling itself; retain both
calls, saved locals and existing high/low assembly. Original rule tests fail
with the old address and pass with this one-line correction. Compat GDP
subfield mapping is separately repaired without changing generated consumers.
See [S38 evidence](m9-t99-s38-gdp-subfields.md).

### T99 S38 Copy DWORD fill byte sequence

Owner-approved sevid019.c S_2703 correction: zero count exits through the
existing cleanup; odd starts rotate the full DWORD into the two existing
WORD locals; the last odd-start store writes only its remaining BYTE.
The original head, loop, selected dirty marker and plane-address mapping
remain. No CPU bulk consumer is enabled. See [S38 evidence](m9-t99-s38-gdp-subfields.md).

The same-file S_2700 Copy WORD fill also exits through its existing cleanup
for zero count before writing/decrementing an odd head. Nonempty WORD behavior
is unchanged. The shared fixture covers empty BYTE, WORD and DWORD fills.

### T99 S39 fixed-profile wrapper removal

The owner authorizes removing only the locally added SOFTPC_STANDALONE
wrappers around nt_cga.c's #undef BIGWIN, ica.c's master-INTR withdrawal,
and ppi.c's snapshot HostPpiState call. The three bodies and their original
repairs remain registered and unchanged. Original XP conditionals and already
excluded #error bodies are not modified. Both production compile contexts
select SOFTPC_STANDALONE; all six preprocessed outputs match byte-for-byte
before/after with line directives omitted. Production +0/-6. Final verification
is recorded in [S39 delivery](m9-t99-s39-wrapper-cleanup.md).

## T99 S41: snapshot adapter cleanup and capture guards

Owner-admitted continuation of S40 at 76e1d839. Four retained local-patch owners
change; no XP subset, #error body, guest algorithm or public interface changes.
HDD command IDs 0–9 now have one file-local table shared by encode/decode;
Mixer uses nt_sb.h declarations only. Queue restore assigns NULL directly.
Queue capture stops at NULL before following next; keyboard capture rejects an
active sequence that cannot be mapped to its original break array. Existing
failure returns and device ownership remain unchanged. These guard defects are
proven for injected inconsistent state, not claimed ordinary guest failures.

Normalized-LF SequenceMatcher(autojunk=False) against pinned XP: fdisk +176/-73
becomes +166/-73; nt_sbmxr +70/-65 becomes +67/-65; quick_ev +303/-135 and keyba
+418/-1214 are unchanged in count. Mirror additions+deletions decrease by 13.
No patch is hidden by changing the upstream or selected-subset baseline.
Verification and final delivery: [S41 evidence](m9-t99-s41-mirror-cleanup.md).


## T99 S42: EGA mouse temporary-coordinate restoration

Owner-admitted original defect repair at 2c0b0646, in the retained XP SP1
base/keymouse/mouse_io.c EGA_graphics_cursor_display body. Capture jap_mouse
once at entry and restore the saved Y/virtual height outside drawing eligibility.
The drawing algorithm, clipping and original conditional/#line structure remain.
No driver activation, product special case, clamp or alternate rendering path.

The file is a real x86/x64 device compile input (EGG/VGG from host_def.h;
V7VGA from the device target). Its historical mouse BOPs are intentionally not
registered by this product, so ordinary guests use their own InPort drivers.
Compiled availability is not evidence of the NTVDM64 incident occurring here.
The source-local regression uses this actual function with real machine/video
memory and a controlled mark callback, and reproduces the seven-call -4889
sequence before repair. No external project's patch or test result is imported.
See [S42 evidence](m9-t99-s42-mouse-coordinate-restoration.md).

## T99 S42 P2: retired legacy DOS mouse source

Owner authorizes whole-file removal of base/keymouse/mouse_io.c and its
Compat instance adapter. All patches in that file, including S42 P1, are
retired with the file, not active retained-source exceptions. P1 evidence
above remains historical. The selected XP corpus excludes this whole file;
its original bytes are not rewritten as a new subset baseline.
The shared mouse_io.h still supplies original mouse/reset declarations and
constants; it is retained. No normal guest path registered the old BOPs.
Snapshot wire fields remain for inactive old archives; installed old-driver
state is rejected before any device restore. InPort remains the single
hardware path and guest drivers remain guest-owned.

## T99 S42 P3: unused NOP and direct VGLOB accessors retired

Owner approves whole-file retirement of base/ccpu386/nop.c and vglob.c.
The latter's include/GDP patches and earlier retained-ABI disposition are
superseded: actual dual-width production/test symbol audits found no callers.
The source manifest c-files drops only nop.c; CMake drops only vglob.c.
This one-line source-list exception implements the approved subset selection.
The CPU decoder handles opcode 0x90 directly. Existing generated C-VID vector,
GDP mapping, callbacks and snapshot behavior remain unchanged. No new accessor
implementation or runtime selection is introduced.

### T100 S1 P31 continuation scope correction

File 284 sevid001.c restores its four T88 continuation calls to XP. Its actual
call graph and dual-architecture actual-rule controls do not demonstrate the
nested activation failure that still justifies patches in other files. This
supersedes retention of those four points, not the historical T88 record or
other files' evidence. It also restores 31 redundant native-address wrappers.
See [P31 audit](m9-t100-progress.md#p31-file-284-sevid001c-audit-and-restoration)
and the complete [range map](m9-t100-sevid001-points.tsv).

### T100 S1 P32 allocation and address minimization

File 285 sevid002.c restores 42 native-address dereferences and original malloc
semantics at 29 sites. Native slot capacity remains necessary; only the three
partial-to-native-width local cases retain calloc. This narrows that file's
existing ABI adaptation without changing other rules' proven requirements.
See the [complete-file audit](m9-t100-progress.md#p32-file-285-sevid002c-audit-and-restoration),
[range map](m9-t100-sevid002-points.tsv) and
[allocation inventory](m9-t100-sevid002-allocations.tsv).

### T100 S1 P33 allocation and address minimization

File 286 sevid003.c restores 55 native-address dereferences and malloc semantics
at 27 sites. Native slot capacities and five partial-to-native-width zeroing
cases remain evidence-qualified ABI residuals. This supersedes blanket calloc
retention in this file, without changing device rules or other files' proofs.
See the [complete-file audit](m9-t100-progress.md#p33-file-286-sevid003c-audit-and-restoration),
[range map](m9-t100-sevid003-points.tsv) and
[allocation inventory](m9-t100-sevid003-allocations.tsv).

### T100 S1 P34 allocation and address minimization

File 287 sevid004.c restores 53 native-address accesses and 26 malloc sites.
Native capacities and six narrow-to-native local reads remain evidence-qualified
ABI residuals. No continuation or device algorithm changes are made. The
original GenericByteFill nested-call defect exposed by focused testing is
separately recorded, not hidden by this restoration or claimed resolved.
See [P34 audit](m9-t100-progress.md#p34-file-287-sevid004c-audit-and-restoration),
[range map](m9-t100-sevid004-points.tsv) and
[allocation inventory](m9-t100-sevid004-allocations.tsv).

### T100 S1 P35 allocation and address minimization

File 288 sevid005.c restores 26 native-address accesses and 31 malloc sites.
Native local capacities and S2275 mixed-width zeroing remain evidence-qualified
owner decisions. XP-relative diff drops 1379 -> 1327 lines and 506 -> 499 ranges;
production +57/-57, no new mirror difference or relocated Compat behavior.
See [P35 audit](m9-t100-progress.md#p35-file-288-sevid005c-audit-and-restoration),
[range map](m9-t100-sevid005-points.tsv) and
[allocation inventory](m9-t100-sevid005-allocations.tsv).

### T100 S1 P36 allocation and address minimization

File 289 sevid006.c restores 85 native-address accesses and 21 malloc sites.
Native capacities and eleven mixed-width move locals retain zeroing as
qualified ABI residuals, not automatic owner approval. XP-relative diff drops
1587 -> 1425 lines and 605 -> 542 ranges; production +106/-106.
See [P36 audit](m9-t100-progress.md#p36-file-289-sevid006c-audit-and-restoration),
[range map](m9-t100-sevid006-points.tsv) and
[allocation inventory](m9-t100-sevid006-allocations.tsv).

### T100 S1 P37 allocation and address minimization

File 290 sevid007.c restores 62 native-address accesses and 27 malloc sites.
Native capacities and five mixed-width move locals remain qualified ABI
residuals pending owner disposition. XP-relative diff drops 1983 -> 1867 lines
and 717 -> 683 ranges; production +89/-89, no new mirror point or device path.
See [P37 audit](m9-t100-progress.md#p37-file-290-sevid007c-audit-and-restoration),
[range map](m9-t100-sevid007-points.tsv) and
[allocation inventory](m9-t100-sevid007-allocations.tsv).

### T100 S1 P38 allocation and address minimization

File 291 sevid008.c restores 76 native-address accesses and 25 malloc sites.
Native capacities and seven mixed-width move locals remain qualified ABI
residuals pending owner disposition. XP-relative diff falls 1515 -> 1371 lines
and 565 -> 505 ranges; production +101/-101. No new mirror patch is added.
See [P38 audit](m9-t100-progress.md#p38-file-291-sevid008c-audit-and-restoration),
[range map](m9-t100-sevid008-points.tsv) and
[allocation inventory](m9-t100-sevid008-allocations.tsv).

### T100 S1 P39 allocation and address minimization

File 292 sevid009.c restores eight native-address expressions and 32 malloc
sites. Native capacities and actual GDP translation remain qualified ABI
residuals. One address wrapper is retained solely because its restoration
increases changed-range count, prohibited by the owner. XP-relative diff
falls 889 -> 873 lines; range count remains 342. Production +40/-40.
See [P39 audit](m9-t100-progress.md#p39-file-292-sevid009c-audit-and-restoration),
[range map](m9-t100-sevid009-points.tsv) and
[allocation inventory](m9-t100-sevid009-allocations.tsv).

### T100 S1 P40 allocation and address minimization

File 293 sevid010.c restores 92 native-address expressions and 25 malloc
sites. Native capacities and seven mixed-width move allocations retain their
qualified ABI differences. One existing store wrapper remains under the
owner's no-increase constraint. XP diff falls 1729 -> 1713 lines and
629 -> 608 ranges; source +117/-117, no new device behavior.
See [P40 audit](m9-t100-progress.md#p40-file-293-sevid010c-audit-and-restoration),
[range map](m9-t100-sevid010-points.tsv) and
[allocation inventory](m9-t100-sevid010-allocations.tsv).

### T100 S1 P42 allocation and address minimization

File 294 sevid011.c restores 52 native address expressions and 27 malloc
calls. Actual GDP translation, native capacities and five mixed-width zeroed
move locals remain qualified residuals pending owner decision. Production
+79/-79; XP diff falls 1233 -> 1139 lines and 482 -> 457 ranges.
See [P42 audit](m9-t100-progress.md#p42-file-294-sevid011c-audit-and-restoration),
[range map](m9-t100-sevid011-points.tsv) and
[allocation inventory](m9-t100-sevid011-allocations.tsv).

### T100 S1 P43 allocation and address minimization

File 295 sevid012.c restores 62 native address expressions and 27 malloc
calls. GDP mapping, native capacities and five mixed-width zeroed move locals
remain qualified ABI residuals pending owner disposition. Production +89/-89;
XP diff falls 1389 -> 1275 lines and 550 -> 509 ranges. No new device fix.
See [P43 audit](m9-t100-progress.md#p43-file-295-sevid012c-audit-and-restoration),
[range map](m9-t100-sevid012-points.tsv) and
[allocation inventory](m9-t100-sevid012-allocations.tsv).

### T100 S1 P44 allocation and address minimization

File 296 sevid013.c restores 81 native address expressions and 20 malloc
calls. Actual GDP mapping, native capacities and twelve mixed-width zeroed
move locals remain qualified ABI residuals pending owner decision. Production
+101/-101; XP diff falls 1505 -> 1351 lines and 581 -> 506 ranges.
See [P44 audit](m9-t100-progress.md#p44-file-296-sevid013c-audit-and-restoration),
[range map](m9-t100-sevid013-points.tsv) and
[allocation inventory](m9-t100-sevid013-allocations.tsv).

### T100 S1 P45 allocation and address minimization

File 297 sevid014.c restores 111 native address expressions and 21 malloc
calls. Actual GDP mapping, native capacities and eleven mixed-width zeroed
move locals remain qualified ABI residuals pending owner disposition. Production
+132/-132; XP diff falls 1793 -> 1587 lines and 678 -> 591 ranges.
See [P45 audit](m9-t100-progress.md#p45-file-297-sevid014c-audit-and-restoration),
[range map](m9-t100-sevid014-points.tsv) and
[allocation inventory](m9-t100-sevid014-allocations.tsv).

### T100 S1 P46 allocation and address minimization

File 298 sevid015.c restores 82 native address expressions and 24 malloc calls.
GDP field mapping, native capacities and eight mixed-width calloc sites remain
qualified ABI residuals pending owner disposition. Production +106/-106;
XP diff falls 1429 -> 1277 lines and 547 -> 519 ranges.
See [P46 audit](m9-t100-progress.md#p46-file-298-sevid015c-audit-and-restoration),
[range map](m9-t100-sevid015-points.tsv) and
[allocation inventory](m9-t100-sevid015-allocations.tsv).

### T100 S1 P47 sevid016 minimization

File 299 restores 69 native address expressions, 23 malloc calls and 24 lines
of original private generated scaffolding. Existing GDP/native local ABI,
selected dirty, CHAIN2 address gap and local continuation differences remain
evidence-qualified owner decisions. Production +116/-92; XP diff falls
1373 -> 1223 lines and 534 -> 471 ranges. No new device patch is introduced.
See [P47 audit](m9-t100-progress.md#p47-file-299-sevid016c-audit-and-restoration),
[range map](m9-t100-sevid016-points.tsv) and
[allocation inventory](m9-t100-sevid016-allocations.tsv).

### T100 S1 P48 sevid017 restoration

File 300 restores ten native-address expressions, 29 malloc calls and 60
original private declaration lines. Existing GDP/native-local ABI, selected
dirty, CHAIN2 address-gap and continuation repairs remain evidence-qualified
owner decisions. Production +99/-39; XP diff decreases 1131 -> 1055 lines
and 367 -> 353 ranges. Dual full qualification passes with the recorded
unchanged-budget timeout retries.
See [P48 audit](m9-t100-progress.md#p48-file-300-sevid017c-audit-and-restoration),
[range map](m9-t100-sevid017-points.tsv) and
[allocation inventory](m9-t100-sevid017-allocations.tsv).

### T100 S1 P49 sevid018 restoration

File 301 restores ten native-address expressions, 28 malloc calls and 60
original private declaration lines. Necessary GDP/native-local ABI, selected
dirty, address-gap and continuation differences remain qualified owner
decisions. Production +98/-38; XP diff falls 1173 -> 1097 lines and
384 -> 368 ranges. 392/392 pass on the first full run.
See [P49 audit](m9-t100-progress.md#p49-file-301-sevid018c-audit-and-restoration),
[range map](m9-t100-sevid018-points.tsv) and
[allocation inventory](m9-t100-sevid018-allocations.tsv).

### T100 S1 P50 sevid019 restoration

File 302 restores 40 native addresses, 20 malloc calls, 168 private declaration
lines, five direct continuation calls and the original shift literal at DIV-123.
The historical DIV-123 statement no longer applies to sevid019; sevid020 is
not yet audited. Necessary GDP/native-local, dirty, layout, fill and continuation
differences remain qualified owner decisions. Production +238/-68; XP diff
falls 1846 -> 1588 lines and 486 -> 428 ranges. Both architectures pass all
registered tests after the overbroad source gate is corrected and rerun.
Original continuation controls show
104 unreleased allocations despite correct pixel output; candidate releases all.
See [file audit](m9-t100-progress.md#file-302-final-source-review-and-qualification-pending),
[range map](m9-t100-sevid019-points.tsv) and
[allocation inventory](m9-t100-sevid019-allocations.tsv).

### T100 S1 P51 sevid020 restoration

File 303 restores nine native addresses, 19 malloc calls, 24 original private
declaration lines, L21_251's direct continuation and the shift-count-zero
literal. DIV-123's historical literal adaptation now applies to neither
sevid019 nor sevid020. Existing GDP/native-local, selected dirty, layout and
five nested continuations remain qualified owner decisions. Production
+53/-31; XP diff falls 1348 -> 1304 lines and 503 -> 493 ranges. Both
architectures pass the full suite without warnings or retries.
See [P51 audit](m9-t100-progress.md#p51-file-303-sevid020c-audit-and-restoration),
[range map](m9-t100-sevid020-points.tsv) and
[allocation inventory](m9-t100-sevid020-allocations.tsv).

### T100 S1 P52 sevid021 restoration

File 304 restores 50 native dereferences and 18 malloc calls. GDP field
mapping, native capacities and 14 mixed-width initializations remain qualified
owner decisions. Production +68/-68; XP diff falls 1481 -> 1381 lines and
583 -> 533 ranges. Both architectures pass the full suite on its first run;
the existing original switch warning is unchanged. Actual-entry controls cover
256 Chain4 cases per width/version; no new guest acceptance is claimed.
See [P52 audit](m9-t100-progress.md#file-304-sevid021c-p52),
[range map](m9-t100-sevid021-points.tsv) and
[allocation inventory](m9-t100-sevid021-allocations.tsv).

### T100 S1 P53 sevid022 restoration

File 305 restores 21 native dereferences and 28 malloc calls. Native GDP
mapping/capacity and four mixed-width initializations remain qualified owner
decisions. Production +49/-49; XP diff falls 1547 -> 1505 lines and
614 -> 593 ranges. Both architectures pass the full suite first run, with
the existing original switch warning unchanged. Actual-body controls cover
96 Chain4 WORD cases per width/version; no new guest acceptance is claimed.
See [P53 audit](m9-t100-progress.md#file-305-sevid022c-p53),
[range map](m9-t100-sevid022-points.tsv) and
[allocation inventory](m9-t100-sevid022-allocations.tsv).

### T100 S1 P54 sevid023 restoration

File 306 restores 23 native dereferences and all 32 malloc calls. Native
GDP mapping/capacities remain qualified owner decisions. Production +55/-55;
XP diff falls 1019 -> 973 lines and 393 -> 370 ranges. Both architectures
pass full regression first run, with no compiler warnings. Actual-body
controls cover 112 cases per width/version; original capacity corrupts x64
heap. Original Chain4 bulk-fill overlap is pending D003, not a new patch.
See [P54 audit](m9-t100-progress.md#file-306-sevid023c-p54),
[range map](m9-t100-sevid023-points.tsv) and
[allocation inventory](m9-t100-sevid023-allocations.tsv).

### T100 S1 P55 sevid024 restoration

File 307 restores ten native dereferences and 25 malloc calls. Native GDP,
capacities and seven mixed-width initializations remain qualified decisions.
Production +35/-35; XP diff decreases 995 -> 975 lines. Continuous ranges
400 -> 406 reflect restored lines separating old differences, not new patches;
owner confirms this does not block exact restoration. Both architectures pass
full regression first run. Original switch warning remains unchanged. Actual
body controls cover 132 cases per width/version; no new guest acceptance.
See [P55 audit](m9-t100-progress.md#file-307-sevid024c-p55),
[range map](m9-t100-sevid024-points.tsv) and
[allocation inventory](m9-t100-sevid024-allocations.tsv).

### T100 S1 P56 correction of counting-only retentions

Restore sevid009.c line 2780 and sevid010.c line 3228 to their pinned XP
counterparts (R0308/R0312). This supersedes P39/P40's retention solely to avoid
contiguous-range fragmentation. No address-adapter calls remain in either file.
Production +2/-2; two differing locations/four replacement-diff lines removed
under fixed original-line correspondence. Heuristic realignment is disclosed
in the evidence, not claimed as additional cleanup. Both widths pass 576
independent pixel cases before/after and the full 392-test regression.
See [P56 evidence](m9-t100-progress.md#p56-correction-revisit-files-292293-sevid009c-and-sevid010c).


### T100 S1 P57 sevid025 restoration

File 308 restores 66 native-pointer dereferences and 26 malloc calls. Native
GDP mapping, all native capacities and six mixed-width zero initializations
remain qualified owner decisions. Production +92/-92, net zero; XP diff
1465 -> 1333 lines, reduction 132; contiguous ranges 558 -> 556. No new mirror
patch is introduced. Actual-body equivalence covers 148 cases per run on each
width, including poisoned malloc; both original-capacity and removed-zeroing
controls fail on x64. D004 records an unchanged original mode-2 pixel discrepancy,
not a repaired bug or guest reproduction. Full regression passes 392/392.
See [P57 audit](m9-t100-progress.md#file-308-sevid025c-p57),
[range map](m9-t100-sevid025-points.tsv) and
[allocation inventory](m9-t100-sevid025-allocations.tsv).

### T100 S1 P58 sevid026 restoration

File 309 restores 25 original native-pointer expressions and 22 malloc calls. Production +47/-47; XP-relative difference 1245 -> 1195 lines, reduction 50. Native capacity and ten mixed-width zero initializations remain pending owner decision. Both architectures pass 156 actual-body equivalence cases and full regression 392/392. See [P58 evidence](m9-t100-progress.md#file-309-sevid026c-p58-in-qualification).

### T100 S1 P59 sevid027 restoration

File 310 restores 41 original native-pointer expressions and 28 malloc calls. Production +69/-69; XP-relative difference 1129 -> 1047 lines, reduction 82. Native capacity and four mixed-width zero initializations remain pending owner decision. RAM-source equivalence passes 56 cases per width; video-source callback is an unverified boundary. Full regression passes 392/392. See [P59 evidence](m9-t100-progress.md#file-310-sevid027c-p59-in-qualification).

### T100 S1 P60 sevid028 restoration

File 311 restores 62 original native-pointer expressions and 30 malloc calls. Production +92/-92; XP-relative difference 1433 -> 1309 lines, reduction 124. Native capacity and two mixed-width zero initializations remain pending owner decision. RAM-source equivalence passes 68 cases per width; video-source callback is an unverified boundary. Full regression passes 392/392. See [P60 evidence](m9-t100-progress.md#file-311-sevid028c-p60-in-qualification).


T100 S1 P76 qualification: cpu_vid.h restores the five original IPT parameter
spellings and removes four explanatory lines. Selected non-ANSI IPT macros
produce identical preprocessed code on both widths. Nine explicit glue provider
declarations remain necessary for actual read/write table initialization.
The historical table above is not the current XP-relative metric; see T100's
ordered evidence for the fourteen-line XP-difference reduction and verification.


T100 S1 P78 qualification supersedes the egacpu.h forward-tag and explicit
relative-header rationale: the redundant tag is removed and the XP evidgen.h
include spelling/location restored. The competing header no longer exists.
The generated globals member type remains evidence-qualified by actual provider
assignment diagnostics. See T100 evidence for current XP-difference metrics;
the earlier historical table does not represent this candidate's current count.


T100 S1 P80 removes the redundant historical pel-panning comment in egaports.h.
Its single live query declaration remains an evidence-qualified owner decision;
actual painter pixel and declaration negatives are recorded in the T100 evidence.
This supersedes the earlier header size rationale, not the later implementation
audit. No additional mirror behavior is introduced.


T100 S1 P81 supersedes the egavideo.h BIOS dot-service declaration rationale:
the original video.c already supplies its exact caller-local declaration, so
the added header copy and explanation are restored away. Fourteen dual-width
object pairs and both final executables establish the stated equivalence.
See T100 evidence for the four-line XP-difference reduction; historical totals
above are not current mirror-diff measurements.


T100 S1 P82 restores emm.h's three host-storage declarations to XP long types
and removes their added MVDM-HOST-DIV-061 explanation. No current implementation
or caller exists, and both reset-object pairs plus final EXEs prove the stated
equivalence. This supersedes only the emm.h rationale, not other files' ABI
points. See T100 evidence for the nine-line XP-difference reduction.


T100 S1 P84 supersedes gmi.h's selected MEM_HANDLERS prototype adaptation
rationale: actual supported IPT macros make its declarations equivalent to XP,
so the original selected member declarations and absence of the added comment
are restored. Existing excluded scaffolding remains. gfx_upd.h also regains
its omitted original STREAM_IO comment. Eight preprocessing pairs and both
EXEs prove the recorded equivalence; XP diff decreases nineteen lines.

### T100 S1 P86 host.h declaration restoration

The historical host.h 4/1/1 entry and DIV-090 rationale are superseded by
R0435 in m9-t100-progress.md. The supported IPT3 macro erases the parameter
list; twenty actual consumer/architecture preprocessed pairs are identical.
The exact XP memset4 declaration is restored and its two-line local comment
removed, reducing XP-relative diff by five lines. The concrete host_def.h
prototype/provider and existing excluded-branch scaffolding are unchanged.
Historical counts above are provenance, not current selected-difference totals.

### T100 S1 P87 host_com.h declaration restoration

Historical host_com.h 3/2/2 counts are superseded by R0436/R0437 in
m9-t100-progress.md. Restore the original documentation example and IPT3
argument text, removing the local DIV-068 header marker. Ten actual full
preprocessed pairs are identical. This removes five XP-relative diff lines
without changing native-width runtime arguments in com.c or Compat serial.c.
The original excluded-body scaffolding remains; historical counts are not
current selected-difference totals.

### T100 S1 P92 quick_ev.h explanation restoration

R0441 removes five added explanation lines, reducing the selected header's
XP-relative additions from 40 to 35. R0442 qualifies the remaining snapshot
records/callback types/entry declarations for owner decision using actual
private-queue and snapshot consumer evidence. This is not automatic retention
approval or a completed audit of quick_ev.c. Existing exclusions are unchanged.
See m9-t100-progress.md for source proof and dual-architecture verification.

### T100 S1 P94 sas.h restoration and type minimization

Historical sas.h overwrite/length counts are superseded by R0443-R0445 in
m9-t100-progress.md. The unused added overwrite declaration is removed; the
inactive sys_addr declaration and original comment/spacing are restored.
Only the selected IHPE-to-PHY_ADDR token remains, matching the original CCPU
storage definition; actual x86/x64 original-declaration countercompiles fail.
Selected XP-relative diff drops by four lines to +1/-1. Existing exclusion and
line-control scaffolding is unchanged, and retention still awaits owner choice.

### T100 S1 P95 Sound Blaster header restoration

R0446-R0450 in m9-t100-progress.md supersede historical sndblst.h counts.
Restore original types, constants, SYNTH_DATA and their original positions;
restore the coupled SbInitialize signature and adjust test declarations.
The header now differs from raw XP only by SbTerminate's returned status and
the 36h command constant (+2/-1), both qualified for owner decision. Header
diff decreases by 73 lines. Whole mixed-file alignment reports a combined
70-line reduction; fixed signature correspondence gives 78. These are distinct
metrics, not newly added mirror behavior. Production +63/-15, tests +2/-2.
Final-source dual-architecture builds/publication and 392/392 tests pass.

### T100 S1 P97 original time declaration restoration

R0452 in m9-t100-progress.md supersedes the timeval.h retention rationale
and MVDM-HOST-DIV-032 marker. Both actual callers use time_t; the Compat
long conversion was not an original-device requirement. Restore XP's exact
time_t declaration and coherently delegate the existing host callback to
time(location). Selected mirror diff +4/-1 becomes zero; existing exclusion
scaffolding is unchanged. Qualification is recorded with R0452, not inferred
from the historical retention entry above.

### T100 S1 P98 VGA header formatting restoration

R0453 restores three original whitespace lines in vgaports.h. Selected
XP-relative +3/-3 becomes zero, without changing the excluded bodies or
line-control structure. Both freshly built/published EXEs are equivalent to
P97 except verified build/PE metadata, so P97's 392/392 runtime evidence is
retained without a repeated suite. Exact original trailing whitespace is
intentional and independently checked against pinned XP.

### T100 S1 P99 video declaration minimization

R0454/R0455 supersede historical video.h selected-patch counts. Remove the
nonessential three-line comment and restore original declaration spacing.
Four declarations remain outside NTVDM because original selected video.c
references them unconditionally; actual x86/x64 declaration-restoration
countercompiles fail on all four names. The +4/-0 residual is qualified pending
owner decision. Selected diff decreases by three lines; no new display path.

### T100 S1 P100 keyboard file audit

R0456-R0460 reconcile keyba.c. Restore original IRQ comment/blank and remove
its replacement explanation: five fewer mirror diff lines, production +2/-3.
The C0 returned-value and selected IRQ-clear differences have independent
actual-controller negative controls on x86/x64. Snapshot extension necessity
is grounded in private state and actual archive callers, with bounded device
roundtrip/callback tests. These residuals and the historical notice remain
qualified owner decisions, not automatically approved retention. Both fresh
EXEs are metadata-equivalent to P99; final focused tests pass 6/6.


### T100 S1 P102 InPort audit

R0462-R0467 reconcile mouse.c against pinned XP. Remove four nonsemantic
comment lines, reducing mirror diff by four lines. The finite-burst versus
periodic-timer difference, enable/HOLD IRQ gating, controller reset, private
snapshot state and default input value remain qualified owner decisions with
explicit source proofs and bounded current tests; historical acceptance alone
is not their evidence. Fresh dual EXEs equal P100 except build metadata;
mouse/checkpoint tests pass 4/4. No new device path is introduced.


### T100 S1 P104 I/O dispatcher restoration

R0472 restores the original empty-port assignment braces and comment in ios.c,
with corresponding line control. Selected code now matches pinned XP; existing
exclusions remain untouched. Source net +3 is mirror diff reduction of three
lines, not a new adaptation. Both published EXEs match P102 except build
metadata; no new runtime test is claimed.


### T100 S1 P106 DMA original-first audit

R0474-R0481 supersede prior at_dma.c retention summaries. Restore original
GLOBAL state visibility, include order and query-branch syntax; remove five
nonsemantic comment lines. Source +8/-11 reduces XP-relative diff by fifteen
lines. Existing query decoding, decrement boundary and unit-aware copy fixes
have independent actual-object negative controls on both widths. Snapshot and
original DSP accessor remain source-qualified owner decisions. Full 392/392
regression and final equivalent EXEs plus 6/6 focused tests pass. No new DMA
implementation or guest-specific behavior is introduced.


### T100 S1 P107 CMOS original-first audit

R0482-R0486 supersede prior cmos.c retention summaries. Restore original scalar
cast, disk comment and memory-comparison parentheses. The last difference
misclassifies an internal error but the selected production repair writes the
same correct bytes/checksum; its necessity for observable behavior was not
established. Source +4/-4 reduces mirror diff by eight lines. Fixed-disk host
presence and private snapshot/queue serialization remain qualified pending
owner decisions. Actual original disk-selection negative controls fail on both
widths. Final dual-EXE builds/publication and full 392/392 regression pass.


### T100 S1 P110 PIC original-first audit

R0488-R0493 supersede prior ica.c retention summaries. Six explanatory comment
lines are removed, reducing mirror diff by six lines. Actual original-body
negative controls establish delayed delivery, master output withdrawal and
CCPU IRET-policy necessity on both widths. Notice/declaration/private-state
residuals remain qualified owner decisions; P109's missing snapshot ICW phase
L001 is not repaired or hidden. Both final published EXEs are P107-equivalent
apart from build metadata; six focused tests and six current-path probes pass.
No new full-suite result is claimed.


### T100 S1 P111 idle detector original-first restoration

R0494 restores both XP word conversions in idle_set. No actual caller requires
expanded parameter values; original thresholds and retained keyboard/timer
idle integration are unchanged. Selected code now matches XP. Source +2/-2
reduces mirror diff by four lines, without a residual decision for this file.
Both final dual EXEs are rebuilt/published and full regression passes 392/392.


### T100 S1 P113 quick_ev.c original-first review

The selected original event/calibration implementation matches pinned XP.
Remove six added explanation lines before the snapshot extension (source
+0/-6; XP-relative added/deleted difference decreases by six). The remaining
230-line snapshot extension and one relocated historical notice are qualified
pending decisions R0496/R0495 in the T100 evidence, not automatically approved
retention. Actual archive consumers and original API limitations are recorded
there. Existing excluded bodies/scaffolding are not re-audited or counted.


### T100 S1 P114 rom.c original-first restoration

Supersede DIV-075/DIV-076 retention for rom.c: restore the original scalar
conversion and display_string implementation. Source +5/-10; XP-relative
added/deleted difference decreases by 15 lines. The original XP UCHAR ROM
segment truncation remains corrected as qualified pending decision R0499;
real scanner/reset consumers and the generated-ROM execution oracle are
recorded in T100 evidence. No excluded-body accounting or new mirror point.


### T100 S1 P116 timer.c original-first minimization

Restore selected original indentation/comments around issueIREQ0 and
updateCount; remove eleven added explanation lines. Source +38/-49,
XP-relative diff delta -43 added/-32 deleted (75 fewer difference lines).
Retained first-event delay guard, estimate/wrap distinction, channel2 POST gate,
snapshot extension and historical notice are qualified decisions R0501-R0505
in the T100 evidence. P115 proves adjacent D005 is still faulty; no new patch
for it is included. Existing excluded bodies/scaffolding are not re-accounted.

### T100 S1 P118 unexp_nt.c terminal restoration

Remove the extra blank line replacing XP's unsupported Ctrl-Z: source +0/-1,
XP-relative added/deleted diff reduced by one line. Actual translation-unit
negative builds prove Ctrl-Z restoration fails both architectures. Its omission
and the relocated historical notice remain qualified decisions R0507/R0508;
the selected interrupt handler matches XP. No excluded-body accounting.

### T100 S1 P119 cga.c original callback declarations

Restore two exact original function-pointer declarations. Added IPT2 vocabulary
expands to () in both supported configurations; full preprocessing differs
only by the two definition spaces. Source +2/-2, XP-relative diff -2 added/-2
deleted, four fewer difference lines. No selected residual remains in this file;
existing excluded bodies and line-control scaffolding are not re-accounted.

### T100 S1 P123 coherent original read-provider declarations

Restore ega_read.c's three original local declarations and initializer spelling;
remove cpu_vid.h's three added reader declarations. This supersedes R0423 only
for those readers: a coherent restoration compiles both consumers/providers
and produces metadata-equivalent final EXEs. The earlier isolated removal
was incomplete evidence. Source +4/-5; combined XP diff decreases nine lines
(-5 added/-4 deleted). Six writer declarations remain separately qualified.
No selected ega_read.c residual remains; exclusion scaffolding is not re-accounted.

### T100 S1 P125 coherent original write-provider declarations

Restore six original ega_writ.c declarations; remove the remaining nine-line
added cpu_vid.h provider block. R0423's writer retention is superseded, completing
the reader restoration already delivered in P123. Two test-only externs stay in
the existing private fixture. Production +6/-10, test +2/-0; XP diff decreases
16 lines (-10 added/-6 deleted). Both final EXEs are metadata-equivalent and
both rebuilt VGA fixtures pass. No selected declaration residual remains in
cpu_vid.h or ega_writ.c; existing exclusion scaffolding is not re-accounted.


### T100 S1 P127 gfx_updt.c original-first minimization

Original-spelling restoration removes added explanations and whitespace.
The existing text updater guard is minimized around actual allocation spans
and dirty-record capacity; arbitrary 160-column/200-row/32-pixel restrictions
are removed. Counter-review rejected a display-bank-based length check and a
full-copy-only replacement: the last visible row must also fit real storage.
R0529-R0535 and actual-body negative controls are in the T100 evidence.
Retained text mapping, dirty/panning/wrap handling, cursor argument and selected
marker wiring remain qualified pending owner decisions. This supersedes the
older blanket retention rationale for this file without approving the residuals.
Existing exclusions are unchanged and not accounted anew. Production +9/-34,
net -25; XP-relative diff decreases 33 lines (-29 added/-4 deleted). Permanent
tests +70/-0. Both final builds and background suites pass; native coverage is
14 passing CTest cases plus the two unchanged Console binaries passing in
explicit hidden Console processes. The default CTest Console startup limitation
remains separately recorded, not misreported as repaired.


### T100 S1 P133 vga_prts.c original-first minimization

The current selected diff is +188/-23 versus +233/-46 before (68 fewer diff
lines). Original cursor branches/expressions are restored where compatible;
required VGA disable/reversed guards and inclusive end remain. Snapshot V7
capture reuses original reads except four raw masked/subfield cases; redundant
DAC/index initialization and added commentary are removed. Production +35/-57,
tests unchanged. R0542-R0548 in T100 evidence supersede blanket historical
retention: required snapshot/cursor/refresh residuals remain qualified pending
owner choice. Both widths build/publish and pass focused plus 188 background
tests each; unaffected native checks are deferred by owner authorization.
Existing excluded bodies are unchanged and receive no new accounting.


### T100 S1 P134 video BIOS original-first review

vga_vide.c matches selected XP without edits. video.c restores original blank
placement and removes explanatory additions, reducing selected XP diff from
+31/-24 to +14/-13 (28 fewer lines). Both BDA aperture and CGA plane-address
groups remain qualified pending decisions R0550-R0551; fresh coherent-original
probes fail actual BIOS address/pixel oracles on x86/x64. Existing exclusions
are not re-accounted. Both final EXEs are metadata-equivalent to P133; both
rebuilt VGA fixtures pass. Production +17/-23, test changes zero. See T100
file evidence for boundaries and owner-decision status.


### T100 S1 P135 video_io.c selected-original equality

R0552 restores original blank placement and corresponding existing line
controls; no selected-source difference remains. Selected XP diff +3/-3 becomes
zero; tracked production +5/-5, tests unchanged. Both builds/publications and
BOP/VGA 2/2 per width pass; EXEs are metadata-equivalent to P134. Existing
excluded bodies receive no new accounting. No retained semantic decision is
needed for this file; earlier owner decisions remain in the T100 evidence.


T100 S1 P136 audits host/inc/cfpu_def.h: removes one redundant comment,
retains the six evidence-qualified little-endian representations and required
ABI reason marker pending owner decision R0554. Existing exclusions are not
re-accounted. See [ordered evidence](m9-t100-progress.md#file-433-cfpu_defh-p136).


T100 S1 P138 supersedes the earlier host_cpu.h common WRITE declaration
retention rationale: current CCPU calls use cpu4gen.h direct c_set* contracts,
not the unused *set*_func vectors. Original declarations are restored and
MVDM-HOST-DIV-102's local marker removed. Only low/high byte order remains
qualified as R0556, with actual controller and scalar negative evidence.
Selected XP diff decreases by 47 lines; source +32/-16 is a different measure.
See [ordered evidence](m9-t100-progress.md#file-436-host_cpuh-p138).


T100 S1 P139 retires host_def.h DIV-070/DIV-057 additions: actual dual-width
header chains already provide allocator/getenv and host_simulate contracts.
Restoring those blocks and original conditional comments reduces XP-relative
diff by 24 lines. NTVDM/CPU_30_STYLE omissions remain qualified owner decisions
R0558/R0559 for the selected independent CCPU CPU_40 build. This supersedes
historical retention rationales, without importing excluded code or altering
Compat. See [ordered evidence](m9-t100-progress.md#file-437-host_defh-p139).


T100 S1 P140 restores host_inc.h's original selected blank/line mapping and
host_rrr.h's two unused original wchar_t declarations. Selected XP diff falls
by five lines. host_gen/host_gfx/host_qev already equal XP; host_hfx retains
only its policy-qualified historical notice R0560 outside existing exclusions.
See [ordered evidence](m9-t100-progress.md#files-438-443-host-generalgraphicsevent-headers-p140).

T100 S1 P141 restores insignia.h's extra blank (one fewer XP diff line).
IHPE native width and source-specific C-VID IUH remain qualified pending
owner decisions R0563/R0564, supported by real compilation/pointer evidence.
See [ordered evidence](m9-t100-progress.md#file-444-hostincinsigniah-p141).


T100 S1 P142 retires nt_event.h DIV-099: the actual GNU90 consumer compiles
the original implicit-int declaration on both widths, and no current caller
uses the variable. R0566 restores the declaration and removes the rationale;
five fewer selected XP diff lines. Other headers 445-450 need no source edit.
See [ordered evidence](m9-t100-progress.md#files-445-451-host-graphics-and-event-headers-p142).


T100 S1 P143 restores nt_fulsc.h's unused original fullscreen declaration
and original blank with unchanged diagnostic anchors (R0567/R0568). Two fewer
selected XP diff lines; no native fullscreen path is enabled.
See [ordered evidence](m9-t100-progress.md#file-452-hostincnt_fulsch-p143).


T100 S1 P144 restores nt_graph.h's unused original stream declaration and blank
layout, and removes its redundant T60 explanation: five fewer selected XP diff
lines. Pan argument/helper declarations remain qualified owner decisions
R0571/R0573; original implementations still have later ordered reviews.
See [ordered evidence](m9-t100-progress.md#file-453-hostincnt_graphh-p144).

T100 S1 P146 restores nt_sb.h's original MM declarations, prototype spelling,
port globals and coherent BOOL providers, and restores the original DMA type
and provider signatures. The coupled XP-relative diff decreases 346 lines.
Header-specific rewrites and duplicate SB_DMA_INFO naming are retired; the
remaining status/service, local SDK declaration and constrained declaration
placement points R0577-R0580 remain qualified owner decisions, not approved
retention. Later provider whole-file audits remain open.
See [ordered evidence](m9-t100-progress.md#file-455-hostincnt_sbh-p146).

T100 S1 P147 restores nt_uis.h's two original keyboard declarations, six
resource constants and spacing. No original keyboard provider or NT service is
enabled. All selected content matches XP and ten selected diff lines disappear.
The earlier removal of these header declarations is no longer a retained patch;
historical provider exclusions are not reopened by this declaration restoration.
See [ordered evidence](m9-t100-progress.md#file-456-hostincnt_uish-p147).


T100 S1 P148 restores selected nt_cga.c spacing/source-line correspondence and
removes obsolete local explanations, reducing selected XP diff by 21 lines.
The old empty-region bulk-copy-underflow rationale is superseded by direct
empty-resize surface-preservation evidence. Text/CGA layout, allocation and
compile-contract residuals R0586-R0593 remain qualified owner decisions.
See [ordered evidence](m9-t100-progress.md#file-457-hostsrcnt_cgac-p148).


T100 S1 P149 removes three non-original nt_ega.c explanations and one trailing
blank: four fewer selected XP diff lines, no executable changes. Three bounds
and three per-scanline panning adaptations remain qualified owner decisions
R0595-R0600 after isolated original-restoration failures on both architectures.
R0594/R0601 are exact nonsemantic restorations, not retained patches.
See [ordered evidence](m9-t100-progress.md#file-458-hostsrcnt_egac-p149).


T100 S1 P150 retires nt_graph.c's extra host-cache resets, deleted soft_reset
and fullscreen checks, and removed stream global/function. Actual production
never sets FULLSCREEN; the former test-only state was not retention evidence.
Original selected formatting is restored and the DAC declaration is minimized.
Selected XP diff decreases 70 lines. Static declarations, host update pairing,
packed selection/width and DAC conversion remain qualified owner decisions.
See [ordered evidence](m9-t100-progress.md#file-459-hostsrcnt_graphc-p150).


T100 S1 P151 restores nt_keycd.c's original BIOS conversion tables and selected
spacing: 127 fewer XP diff lines, production +128/-5, no test changes. The
three missing NT includes, original BIOS converter omission and two table-bound
repairs remain qualified owner decisions R0617/R0619/R0621, supported by dual
compiler/linker and independent bounds-trap evidence. No new input path exists.
See [ordered evidence](m9-t100-progress.md#file-460-hostsrcnt_keycdc-p151).


T100 S1 P152 completes nt_munge.c review without code changes. Its existing
26 XP diff lines form the shared panning unit; coherent whole-original
restoration fails all ten corresponding pixel matrices while current passes.
Includes and both original plane-mask branches are independently checked.
R0622-R0626 remain qualified owner decisions, not approved retention.
See [ordered evidence](m9-t100-progress.md#file-461-hostsrcnt_mungec-p152).


T100 S1 P153 restores nt_sb.c original declarations, independent helpers,
port-switch structure, diagnostics and formatting: 412 fewer XP diff lines,
production +415/-37, no permanent test changes. Remaining host ownership,
snapshot, error and runtime handoff differences are qualified owner decisions
R0627-R0639, with dual-width compilation/withdrawal/boundary evidence. Full
qualification passes 392/392 including native suites. No second audio path is
activated; provider internals remain later files in the frozen order.
See [ordered evidence](m9-t100-progress.md#file-462-hostsrcnt_sbc-p153).


T100 S1 P154 restores nt_sbdsp.c original independent function bodies, declarations,
diagnostics and structure: 1628 fewer XP diff lines, production +1257/-341,
tests +2/-0. R0640-R0656 retain only evidence-qualified owner decisions.
The actual original PauseDMA native query fails the active Single-DMA pause
fixture on both widths because production does not initialize GetPositionProc;
current passes. The earlier prototype-only restoration claim is withdrawn.
All 392 final-source tests and the added two-width regression pass. No second
native audio owner is activated; no guest binary is changed.
See [ordered evidence](m9-t100-progress.md#file-463-hostsrcnt_sbdspc-p154).


T100 S1 P155 restores nt_sbfm.c original selected behavior, batch helper,
independent declarations/functions and formatting: 189 fewer XP diff lines,
production +171/-26, tests +4/-1. The old note-register timer-status expansion
and its fixture expectation were not XP behavior; both return to the original
AD_MASK guard. Same-fixture negative/positive comparison proves the change on
both widths. Full final qualification passes 392/392. R0657/R0662/R0663 retain
qualified native-header, NTVDM host and archive decisions, supported by compile
failures and field-withdrawal assertions. No native FM output is activated.
See [ordered evidence](m9-t100-progress.md#file-464-hostsrcnt_sbfmc-p155).

## T100 S1 P156 nt_sbmid.c original-first reconciliation

Restores original declarations, six complete inactive native helpers and matching
parser structure; source +438/-37, tests +16/-0, XP diff reduced by 407 lines.
The actual output remains the single existing Compat/Lib path. R0665-R0672 in
[the audit evidence](m9-t100-progress.md#file-465-hostsrcnt_sbmidc-p156) supersede
blanket retention claims: copied-message, host lifetime, archive and pause
differences remain qualified owner choices. Unchanged original inactive defects
are recorded there, not silently patched or sent to TODO. Final-source dual-width
builds and all 392 tests pass; excluded bodies receive no new accounting.

## T100 S1 P157 nt_sbmxr.c original-first reconciliation

Every original XP line is restored; only 48 local added lines remain, reducing
XP-relative diff by 84 lines. Source +69/-23; tests +5/-0. The native handle
branches have no active opener; output still uses the existing Compat/Lib path.
The zero special case was proved unnecessary and removed. R0674-R0676 retain
qualified owner choices for archive, host application and composed gain, as
recorded in [the audit evidence](m9-t100-progress.md#file-466-hostsrcnt_sbmxrc-p157).
Final-source dual-width builds and all 392 tests pass. Original direct-volume
underflow/overwrite evidence is not a newly applied mirror patch or TODO transfer.

## T100 S1 P158 nt_sound.c original-first reconciliation

Restores original declarations, inactive native handle/count and cleanup;
source +23/-11, no permanent test changes, XP diff reduced by 30 lines.
The active PPI/Timer2 algorithm and existing Compat/Lib sink remain unchanged.
Native-header, PlaySound macro, host-lock ABI and output-endpoint residuals
remain qualified owner decisions R0677/R0678/R0680/R0681; R0679 is restored.
Both cached builds/publication and all 392 tests pass. Finite native Beep and
actual-body cleanup evidence are bounded as recorded in
[the audit evidence](m9-t100-progress.md#file-467-hostsrcnt_soundc-p158).
Existing exclusions receive no new bookkeeping.

## T100 S1 P159 nt_vga.c original-first reconciliation

Removes four unnecessary explanation lines and one trailing blank: production
+0/-5, tests unchanged, five fewer XP diff lines. Four current standard-painter
boundary blocks remain evidence-qualified owner choices R0683-R0686. Exact
original-body and nonempty-only restoration failures are distinguished from
real BIOS-selected V7 mode publication and artificial boundary inputs in
[the audit evidence](m9-t100-progress.md#file-468-hostsrcnt_vgac-p159).
Final-source cached dual builds/publication and all 392 tests pass. Existing
excluded bodies are unchanged and receive no new accounting.
