#!/bin/bash
# prova nell'emulatore: installa, apre, gioca un momento, fotografa
A=$(ls out/apk/PaninoCarino_V*.apk); E=esito; f() { adb exec-out screencap -p > $E/$1.png; }
adb shell settings put global hide_error_dialogs 1; adb shell settings put secure immersive_mode_confirmations confirmed; adb install -r $A; adb logcat -c; adb shell am start -W -n it.peppe.paninocarino/.Gioco; sleep 40; f 1_titolo; S=$(adb shell wm size | grep -oE '[0-9]+x[0-9]+' | tail -1); H=${S%x*}; W=${S#*x}; [ $H -gt $W ] && { t=$H; H=$W; W=$t; }; echo "schermo ${W}x$H"
adb shell input tap $((W/2)) $((H*41/100)); sleep 7; f 2_gioco; adb shell input keyevent 4; sleep 4; f 3_indietro_pausa; adb shell input keyevent 4; sleep 3; f 4_indietro_riprende
adb shell input keyevent 3; sleep 5; adb shell am start -n it.peppe.paninocarino/.Gioco; sleep 8; f 5_ritorno_in_pausa; adb shell dumpsys window | grep -m1 mCurrentFocus; adb logcat -d | grep -iE "AndroidRuntime|FATAL|chromium.*(error|Uncaught)" | head -20
