// ux0folders — kernel-плагин для PS Vita (taiHEN).
// При каждой загрузке консоли ждёт, пока смонтируется ux0:, и создаёт стандартные папки.
// Уже существующие папки и файлы не трогает.

#include <stddef.h>
#include <psp2kern/types.h>
#include <psp2kern/kernel/modulemgr.h>
#include <psp2kern/kernel/threadmgr.h>
#include <psp2kern/io/dirent.h>
#include <psp2kern/io/stat.h>

#ifndef SCE_ERROR_ERRNO_EEXIST
#define SCE_ERROR_ERRNO_EEXIST 0x80010011
#endif

// Родительские папки должны идти раньше вложенных.
static const char *const k_dirs[] = {
	"ux0:/app",
	"ux0:/appmeta",
	"ux0:/bgdl",
	"ux0:/bgdl/t",
	"ux0:/data",
	"ux0:/license",
	"ux0:/music",
	"ux0:/patch",
	"ux0:/picture",
	"ux0:/pspemu",
	"ux0:/pspemu/ISO",
	"ux0:/pspemu/PSP",
	"ux0:/pspemu/PSP/GAME",
	"ux0:/pspemu/PSP/SAVEDATA",
	"ux0:/tai",
	"ux0:/temp",
	"ux0:/theme",
	"ux0:/user",
	"ux0:/video",
};
#define DIR_COUNT ((int)(sizeof(k_dirs) / sizeof(k_dirs[0])))

#define WAIT_STEP_US   (500 * 1000)  // проверять ux0: каждые 0.5 с
#define WAIT_TRIES     240           // максимум ~2 минуты ожидания
#define MKDIR_PASSES   30            // повторы, если ux0: ещё не готов

static int ux0_ready(void) {
	SceUID fd = ksceIoDopen("ux0:");
	if (fd < 0)
		return 0;
	ksceIoDclose(fd);
	return 1;
}

static int worker(SceSize args, void *argp) {
	int i, pass, tries;

	for (tries = 0; tries < WAIT_TRIES && !ux0_ready(); tries++)
		ksceKernelDelayThread(WAIT_STEP_US);

	if (tries < WAIT_TRIES) {
		for (pass = 0; pass < MKDIR_PASSES; pass++) {
			int failed = 0;
			for (i = 0; i < DIR_COUNT; i++) {
				int ret = ksceIoMkdir(k_dirs[i], 0777);
				if (ret < 0 && ret != (int)SCE_ERROR_ERRNO_EEXIST)
					failed = 1;
			}
			if (!failed)
				break;
			ksceKernelDelayThread(WAIT_STEP_US * 2);
		}
	}

	return ksceKernelExitDeleteThread(0);
}

void _start() __attribute__ ((weak, alias ("module_start")));

int module_start(SceSize argc, const void *args) {
	SceUID thid = ksceKernelCreateThread("ux0folders", worker, 0x3C, 0x4000, 0, 0, NULL);
	if (thid >= 0)
		ksceKernelStartThread(thid, 0, NULL);
	return SCE_KERNEL_START_SUCCESS;
}

int module_stop(SceSize argc, const void *args) {
	return SCE_KERNEL_STOP_SUCCESS;
}
