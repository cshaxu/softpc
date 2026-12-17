# M9 T106 S14 Sound Blaster resource boundary

好，验收通过，收口Td S29，准入T106 S14，消除App对Compat的声卡资源依赖，修复对应门禁盲区，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。

Owner accepted ce2be0fb. The reviewed [change](M9-T106-S14-sb-resource-boundary-proposal.md)
isolates the resource bits, removes the private include path and checks
Product imports. [Verification](../etc/evidence/softpc/m9-t106-s14-sb-resource-boundary.md)
covered 221 cases, both publications and unchanged generated instructions.
S14 is closed. T106 remains open.
