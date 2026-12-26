#include <psp2kern/kernel/modulemgr.h>
#include <psp2kern/kernel/debug.h>
#include <taihen.h>


#define LOG(fmt, ...) ksceKernelPrintf("[psp2debugshell]: " fmt "\n", ##__VA_ARGS__)

static tai_hook_ref_t ref_k, ref_u;
static SceUID hook_kernel = -1, hook_user = -1;

static int kernel(void) { TAI_CONTINUE(int, ref_k); return 1; }
static int user(void) { TAI_CONTINUE(int, ref_u); return 1; }

void _start() __attribute__((weak, alias("module_start")));

int module_start(SceSize argc, const void *args) {
    hook_kernel = taiHookFunctionExportForKernel(KERNEL_PID, &ref_k, "SceSysmem", TAI_ANY_LIBRARY, 0xCAD47130, kernel); //ksceSblQafMgrIsAllowSystemAppDebug
    hook_user = taiHookFunctionExportForKernel(KERNEL_PID, &ref_u, "SceVshBridge", TAI_ANY_LIBRARY, 0x31AACDD2, user); //vshSblQafMgrIsAllowSystemAppDebug

    if(hook_kernel >= 0)
        LOG("GOOD! 0x%08X", hook_kernel);
    else
        LOG("NG 0x%08X", hook_kernel);

    if(hook_user >= 0)
        LOG("GOOD! 0x%08X", hook_user);
    else
        LOG("NG 0x%08X", hook_user);

    return SCE_KERNEL_START_SUCCESS;
}

int module_stop(SceSize argc, const void *args) {
    if (hook_user >= 0) taiHookReleaseForKernel(hook_user, ref_u);
    if (hook_kernel >= 0) taiHookReleaseForKernel(hook_kernel, ref_k);
    return SCE_KERNEL_STOP_SUCCESS;
}