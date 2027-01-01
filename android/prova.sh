#!/bin/bash
# prova nell'emulatore: installa, apre, gioca un momento, fotografa
A=$(ls out/apk/PaninoCarino_V*.apk); E=esito; f() { adb exec-out screencap -p > $E/$1.png; }
adb shell settings put secure immersive_mode_confirmations confirmed; adb install -r $A; adb logcat -c; adb shell am start -W -n it.peppe.paninocarino/.Gioco; sleep 40; f 1_titolo; S=$(adb shell wm size | grep -oE '[0-9]+x[0-9]+' | tail -1); H=${S%x*}; W=${S#*x}; [ $H -gt $W ] && { t=$H; H=$W; W=$t; }; echo "schermo ${W}x$H"
adb shell input tap $((W/2)) $((H*41/100)); sleep 25; f 2_gioco; adb shell input swipe $((W/2)) $((H/2)) $((W/2-200)) $((H/2)) 150; sleep 8; f 3_mossa; adb shell input keyevent 4; sleep 6; f 4_indietro
adb shell input keyevent 3; sleep 4; adb shell input swipe 1200 900 1200 200; sleep 5; f 6_icone; adb shell am start -n it.peppe.paninocarino/.Gioco; sleep 6; f 5_ritorno; adb shell dumpsys window | grep -m1 mCurrentFocus; adb logcat -d | grep -iE "AndroidRuntime|FATAL|chromium.*(error|Uncaught)" | head -20
