# M9 Td S30 direct include rules

Owner accepted 7b8e7b3b. The [brief](M9-Td-S30-header-inventory-proposal.md)
and [inventory](../etc/evidence/softpc/m9-td-s30-headers.md) cover the
rule change and 407 candidates. Documentation and residue checks passed.
S30 is closed. T106 S15 takes the migration.

验收 S14，准入 Td S30。第一阶段，先通过 Td 将规则写入 docs/rules/CODING.md，必要时同步架构和设计文档。明确组件、内部子组件、平台实现与测试夹具的所有权。除 XP 镜像及对应生成模板另行治理外，所有跨组件直接引用的项目头文件必须以 _interface.h 结尾，包括接口头自身的依赖。后缀是必要条件，依赖方向和消费者授权仍须合法。禁止反向依赖、跨组件直接包含实现文件。同组件内部及其自身白盒单测可访问自身私有头。外部单测、集成测试及跨组件共享夹具遵守同一规则。系统和第三方头按来源区分。
