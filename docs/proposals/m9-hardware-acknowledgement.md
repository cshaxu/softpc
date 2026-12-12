# Hardware interrupt acknowledgement

> 请只读核实并尝试精简 src/app-softpc/compat/platform.c 中 host_set_hw_int() 的 CPU 中断枚举硬编码。
> 当前使用 c_cpu_interrupt((CPU_INT_TYPE)2, 0)，并有三行注释解释为规避 ica.h 的 CPU_HW_INT 宏冲突。
> 但 ica.h 的 CPU_HW_INT=0 受 !CPU_30_STYLE && !CPU_40_STYLE 限制，当前生产与测试配置均应核实是否实际启用了 CPU_40_STYLE。
> 若所有支持配置的预处理结果均确认 CPU_HW_INT 正确解析为 cpuint_c.h 的枚举值 2，请直接恢复符号引用：
> c_cpu_interrupt(CPU_HW_INT, 0);
> 删除已失效的历史解释，不新增宏、别名或兼容分支。
> 同时扩展 hardware_acknowledgement 测试，通过真实 host_set_hw_int() 入口触发事件，验证 -1、0、255 应答的消费与分派行为，覆盖 SPC386 和 SPC486。
> evidgen.h 已与 XP 固定 Git blob 完全一致，无须修改。

Check the event type where the host call is compiled and the request bit
where the CPU consumes it. Preserve the existing acknowledgement and dispatch
observers. Keep the recovered mirror unchanged.

## S1 verification

GCC -E -dD with the MinGW Makefiles and Ninja Release compilation
databases shows CPU_40_STYLE in both platform objects and in
platform_failure_smoke.c, which includes the implementation. Ninja's
cache option changes only the compiler launcher. In each host context
CpuInt_c.h supplies CPU_HW_INT and a scratch static assertion verified
its value is 2. The CCPU switch raises bit zero. The separate profile
fixtures lack CPU_40_STYLE and see ica.h's bit index 0. They observe the
mask and call the host without supplying an event number.

Both platform objects match their pre-change builds byte for byte.
The profile tests observe a clear request, raise it through the host,
then check one acknowledgement and a cleared request. A reply of -1
causes no dispatch. Replies 0 and 255 dispatch once with the exact
vector. Omitting the notification in an isolated object failed the
pending-bit and acknowledgement checks for all three cases on both CPUs.

Searching src and test for numeric CPU_INT_TYPE casts and numeric
c_cpu_interrupt calls found only the replaced site. The XP evidgen.h
blob remains 8507aabad008bd180314e30d07bd175e3e702f7b.
Production +1/-4 in platform.c, tests +5/-2 in cpu_profile_smoke.c.

The full cached x86 build and unchanged repeat passed. The previous
publication failed the stale timestamp control as expected. Both CPU
profiles, IRQ and platform failure passed, followed by 182 units and
16 checks. Published softpc32.exe SHA-256
`cb13a6c1ea8f614dee7100563754fb77a34b5e8e5b66be162ee0d52be490409e`.
