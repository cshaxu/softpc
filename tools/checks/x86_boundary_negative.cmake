include("${CMAKE_CURRENT_LIST_DIR}/fixture_check.cmake")
set(fixture "${CMAKE_CURRENT_BINARY_DIR}/x86-boundary-fixture")
file(REMOVE_RECURSE "${fixture}")
file(MAKE_DIRECTORY "${fixture}/src/app-softpc/product" "${fixture}/src/app-softpc/machine" "${fixture}/src/app-softpc/compat"
    "${fixture}/src/x86-debug" "${fixture}/src/x86-ibmpc"
    "${fixture}/src/emulator" "${fixture}/src/lib" "${fixture}/src/app-softpc/softpc.new")
file(WRITE "${fixture}/src/app-softpc/machine/vm_interface.h" "#include <emulator/machine/machine_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/product/composed_machine.c" "#include <app-softpc/machine/vm_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/product/legal.c" "#include <lib/storage/file_interface.h>\n")
file(WRITE "${fixture}/src/emulator/legal.c" "#include <lib/base/sync_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/machine/legal.c" "#include <app-softpc/compat/platform_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/compat/device.h" "/* private */\n")
file(WRITE "${fixture}/test/app-softpc/compat/legal.c" "#include \"compat/device.h\"\n")
file(WRITE "${fixture}/test/integration/app-softpc/legal.c" "#include \"compat/platform_interface.h\"\n")
file(WRITE "${fixture}/src/app-softpc/compat/legal.c" "#include <lib/storage/medium_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/softpc.new/legal.c" "#include <app-softpc/compat/ccpu/lifecycle_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/softpc.new/original.c" "#include <compat/devices/snapshot_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/product/values.c" "#include <app-softpc/sb_config_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/compat/values.c" "#include <app-softpc/sb_config_interface.h>\n")
file(WRITE "${fixture}/src/app-softpc/machine/device.h" "/* local */\n")
file(WRITE "${fixture}/src/app-softpc/machine/shadow.c" "#include \"device.h\"\n")
file(WRITE "${fixture}/src/app-softpc/softpc.new/base/ccpu386/fpu.c" "#include \"cfpu_def.h\"\n")
file(WRITE "${fixture}/src/app-softpc/compat/ccpu/cfpu_def.h" "/* XP */\n")
file(WRITE "${fixture}/test/app-softpc/compat/platform_failure_smoke.c" "#include <machine/machine_interface.h>\n")
set(roots "-I${fixture}/src/app-softpc/compat -I${fixture}/src/app-softpc/softpc.new/base/inc -I${fixture}/src/app-softpc")
file(WRITE "${fixture}/compile_commands.json"
    "[{\"directory\":\"${fixture}\",\"file\":\"src/app-softpc/machine/shadow.c\",\"command\":\"cc ${roots}\"}]")
file(WRITE "${fixture}/src/app-softpc/softpc.new/host/src/nt_sound.c" "/* mirror */\n")
file(WRITE "${fixture}/test/app-softpc/softpc.new/host/src/sound_state_smoke.c"
    "#include \"softpc.new/host/src/nt_sound.c\"\n")
file(APPEND "${fixture}/src/app-softpc/machine/legal.c" [=[
const char *s = "\"/* // #include <compat/device.h>";
/*
#include "compat/device.h"
*/
// continued comment \
#include "compat/device.h"
#include /* device */ "compat/platform_interface.h"
#include "softpc.new/host/inc/nt_graph.h"
]=])
check_fixture(x86_boundary "${fixture}" pass)
set(probe "${fixture}/src/app-softpc/machine/probe.c")
file(WRITE "${probe}" "#include /* device */ \"compat/device.h\"\n")
check_fixture(x86_boundary "${fixture}" "compat/device[.]h")
foreach(ending IN ITEMS LF CRLF)
    file(CONFIGURE OUTPUT "${probe}" CONTENT "#include \\\n \"compat/device.h\"\n" NEWLINE_STYLE ${ending})
    check_fixture(x86_boundary "${fixture}" "compat/device[.]h")
endforeach()
file(REMOVE "${probe}")
foreach(header IN ITEMS device.h ../../../compat/device.h)
    file(WRITE "${fixture}/src/app-softpc/machine/shadow.c" "#include <${header}>\n")
    check_fixture(x86_boundary "${fixture}" "x86 boundary")
endforeach()
file(REMOVE "${fixture}/src/app-softpc/machine/shadow.c")
file(WRITE "${fixture}/src/app-softpc/softpc.new/base/ccpu386/fpu.c" "#include <cfpu_def.h>\n")
check_fixture(x86_boundary "${fixture}" "x86 boundary")
file(REMOVE "${fixture}/src/app-softpc/softpc.new/base/ccpu386/fpu.c")
file(WRITE "${fixture}/src/app-softpc/compat/sb_resources.h" "#include <app-softpc/sb_config_interface.h>\n")
set(test "${fixture}/test/app-softpc/product/config_smoke.c")
file(WRITE "${test}" "#include <compat/sb_resources.h>\n")
check_fixture(x86_boundary "${fixture}" "x86 boundary")
file(REMOVE "${test}")
foreach(pair IN ITEMS
    "../test/app-softpc/compat/probe.c|machine/machine_interface.h"
    "app-softpc/softpc.new/base/ccpu386/other.c|cfpu_def.h"
    "app-softpc/softpc.new/base/system/example.c|compat/device.h"
    "app-softpc/machine/probe_interface.h|compat/device.h"
    "app-softpc/machine/probe.c|../compat/device.h"
    "app-softpc/machine/probe.c|App-SoftPC\\Compat\\device.h"
    "app-softpc/machine/probe.c|compat/backend.c"
    "app-softpc/machine/probe.c|softpc.new/host/src/nt_sound.c"
    "app-softpc/machine/probe.c|lib/types/test_interface.h"
    "app-softpc/compat/probe.c|machine/machine_interface.h"
    "app-softpc/product/probe.c|compat/platform_interface.h"
    "../test/app-softpc/machine/probe.c|compat/device.h"
    "../test/integration/app-softpc/probe.c|compat/backend.c"
    "../test/integration/app-softpc/probe.c|machine/machine.h"
    "../test/integration/app-softpc/probe.c|lib/audio/pcm/stream.c"
    "../test/app-softpc/machine/probe.c|lib/kvm-base/worker_interface.h"
    "app-softpc/product/config.c|compat/sb_resources.h"
    "app-softpc/product/config.c|sb_resources.h"
    "app-softpc/product/config.c|./App-SoftPC/Compat/sb_resources.h"
    "app-softpc/product/config.c|machine/vm_interface.h"
    "app-softpc/product/config.c|softpc.new/base/inc/cpu4.h"
    "app-softpc/sb_config_interface.h|compat/sb_resources.h"
    "app-softpc/product/config.c|../machine/vm_interface.h" "app-softpc/product/main.c|app-softpc/machine/vm_interface.h"
    "app-softpc/product/composed_machine.h|app-softpc/machine/vm_interface.h" "app-softpc/product/main.c|app-softpc/compat/platform.h"
    "app-softpc/product/extensions.h|../compat/platform.h" "app-softpc/machine/vm_interface.h|app-softpc/compat/platform.h"
    "app-softpc/machine/driver.c|app-softpc/product/config.h" "app-softpc/compat/platform.c|emulator/machine/machine_interface.h"
    "app-softpc/product/composed_machine.c|app-softpc/machine/driver.h" "app-softpc/compat/platform.c|../machine/driver.h"
    "emulator/control.c|../app-softpc/machine/vm_interface.h" "emulator/control.c|../app-softpc/compat/platform.h"
    "emulator/control.c|app-softpc/softpc.new/base/inc/cpu4.h" "emulator/control.c|app-softpc/x86/config.h"
    "lib/boundary.c|../emulator/machine/machine_interface.h" "lib/boundary.c|../app-softpc/machine/driver.h"
    "lib/boundary.c|app-softpc/compat/platform.h" "lib/boundary.c|app-softpc/softpc.new/base/inc/cpu4.h"
    "app-softpc/softpc.new/core.c|app-softpc/machine/driver.h" "app-softpc/softpc.new/core.c|emulator/machine/machine_interface.h"
    "emulator/control.c|../x86-debug/product/protocol_interface.h"
    "lib/boundary.c|x86-debug/product/protocol_interface.h"
    "app-softpc/compat/platform.c|x86-debug/product/protocol_interface.h"
    "app-softpc/softpc.new/core.c|x86-debug/product/protocol_interface.h")
    string(REPLACE "|" ";" parts "${pair}")
    list(GET parts 0 path)
    list(GET parts 1 header)
    file(WRITE "${fixture}/src/${path}" "#include \"${header}\"\n")
    check_fixture(x86_boundary "${fixture}" "x86 boundary")
    file(REMOVE "${fixture}/src/${path}")
endforeach()
file(WRITE "${fixture}/src/app-softpc/product/composed_machine.c" "void f(void) { vm_driver_create(0, 0); }\n")
check_fixture(x86_boundary "${fixture}" "x86 boundary")
file(REMOVE "${fixture}/src/app-softpc/product/composed_machine.c")
file(WRITE "${fixture}/src/emulator/absolute.c" "#include \"${fixture}/src/app-softpc/machine/driver.h\"\n")
check_fixture(x86_boundary "${fixture}" "x86 boundary")
file(REMOVE_RECURSE "${fixture}")
