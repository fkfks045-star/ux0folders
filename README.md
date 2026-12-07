# ux0folders (PS Vita, taiHEN kernel plugin)

При каждой загрузке Vita ждёт, пока смонтируется ux0: (карта памяти), и создаёт папки:
app, appmeta, bgdl/t, data, license, music, patch, picture, pspemu/(ISO, PSP/GAME, PSP/SAVEDATA),
tai, temp, theme, user, video. Существующее не трогает.
Сам раздел ux0 плагин создать не может — это карта памяти. Он создаёт структуру папок на ней.
Список папок меняется в массиве k_dirs в main.c.

## Сборка без установки VitaSDK
1. Залей папку в репозиторий на GitHub.
2. Вкладка Actions -> build -> Run workflow.
3. Скачай артефакт ux0folders.skprx.

## Сборка локально
    export VITASDK=/usr/local/vitasdk
    mkdir build && cd build && cmake .. && make

## Установка
1. Положи ux0folders.skprx в ur0:tai/ (именно ur0, не ux0 — ux0 может быть пустым).
2. В config.txt (ur0:tai/config.txt, а если есть ux0:tai/config.txt — то в него) добавь под *KERNEL:
       *KERNEL
       ur0:tai/ux0folders.skprx
3. Сделай копию config.txt заранее. Перезагрузи Vita (Reload taiHEN config из VitaShell или полный рестарт).
