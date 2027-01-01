#!/bin/bash
# APK di PaninoCarino senza Gradle: serve solo l'SDK Android. La firma e' quella semplice dell'app, uguale a ogni versione cosi' si installa sopra la precedente.
set -e; cd "$(dirname "$0")"; S=${ANDROID_HOME:-$ANDROID_SDK_ROOT}; BT=$(ls -d $S/build-tools/3[4-9]* | grep -v rc | sort -V | tail -1); J=$S/platforms/android-35/android.jar
V=$(grep -m1 -oP '#define VERS "V\K[0-9]+' ../src/core.c); N=$((10#$V)); O=../out/apk; rm -rf $O; mkdir -p $O/c $O/a; cp ../index.html $O/a/
$BT/aapt2 compile --dir res -o $O/res.zip
$BT/aapt2 link -o $O/b.apk -I $J --manifest AndroidManifest.xml --min-sdk-version 26 --target-sdk-version 35 --version-code $N --version-name V$V -A $O/a $O/res.zip
javac -source 8 -target 8 -Xlint:-options -cp $J -d $O/c src/*.java; $BT/d8 --release --min-api 26 --lib $J --output $O $(find $O/c -name '*.class'); (cd $O; zip -qj b.apk classes.dex)
$BT/zipalign -f 4 $O/b.apk $O/z.apk; $BT/apksigner sign --ks firma.p12 --ks-pass pass:paninocarino --ks-key-alias panino --out $O/PaninoCarino_V$V.apk $O/z.apk
$BT/apksigner verify --print-certs $O/PaninoCarino_V$V.apk | head -2; $BT/aapt2 dump badging $O/PaninoCarino_V$V.apk | head -3; echo V$V > $O/versione; echo $BT > $O/bt
