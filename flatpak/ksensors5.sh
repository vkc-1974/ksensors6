#!/bin/bash

progName=$(basename "$0")
progFile=${0/\/bin/\/sbin}
options=$1

confFile=$progName"rc"
confHomePath=$HOME"/.config"
confHomeFile=$confHomePath"/"$confFile
confAppFile=$XDG_CONFIG_HOME"/"$confFile

txtDate=$(date +%Y-%m-%d_%H:%M:%S)

shareHomePath=$HOME"/.local/share"
desktopFile=$(find "$shareHomePath" -follow -path "*/current/active/export/*" -name "$FLATPAK_ID.desktop")
iconsFilesPath=${desktopFile/export\/*\/applications\/*/files/share/icons}
iconsExportsPath=${iconsFilesPath/app\/*\/current\/active\/files/exports}
testIconsFile=$iconsFilesPath"/hicolor/32x32/apps/net.sourceforge.ksensors5.png"

if [ $(expr "$options" : ".*DEBUG") != 0 ]; then
    echo -e "\n - SETUP: parameters detected"

    echo "progName: "$progName
    echo "progFile: "$progFile
    echo "options: "$options
    echo "confFile: "$confFile
    echo "confHomePath: "$confHomePath
    echo "confHomeFile: "$confHomeFile
    echo "confAppFile: "$confAppFile
    echo "txtDate: "$txtDate
    echo "shareHomePath: "$shareHomePath
    echo "desktopFile: "$desktopFile
    echo "iconsFilesPath: "$iconsFilesPath
    echo "iconsExportsPath: "$iconsExportsPath
    echo "testIconsFile: " $testIconsFile
fi

# setup ksensors5 config, icons, and ksensors5 autostart
if [ "$confHomeFile" ] && [ "$confAppFile" ]; then
    if ! [ -f "$confHomeFile" ] || ! [ -h "$confHomeFile" ] || [ $(expr "$options" : ".*SETUP") != 0 ]; then

# setup ksensors5 config
	if [ -f "$confHomeFile" ] || [ -h "$confHomeFile" ]; then
	    echo -e "\n - SETUP: save ksensors5 config"

	    if [ $(expr "$options" : ".*DEBUG") != 0 ]; then
		echo mv "$confHomeFile" "$confHomeFile""-""$txtDate"
	    fi

	    mv "$confHomeFile" "$confHomeFile""-""$txtDate"
	fi

	echo -e "\n - SETUP: setup ksensors5 config"

	if ! [ -f "$confAppFile" ]; then
	    if [ $(expr "$options" : ".*DEBUG") != 0 ]; then
		echo touch "$confAppFile"
	    fi

	    touch "$confAppFile"
	fi

	if [ $(expr "$options" : ".*DEBUG") != 0 ]; then
	    echo ln -s -f "$confAppFile" "$confHomeFile"
	fi

	ln -s -f "$confAppFile" "$confHomeFile"

# setup ksensors5 autostart
	if [ -f "$desktopFile" ] || [ -h "$desktopFile" ]; then
	    echo -e "\n - SETUP: setup ksensors5 autostart"

	    if [ $(expr "$options" : ".*DEBUG") != 0 ]; then
		echo mkdir -p "$confHomePath""/autostart"
		echo cp -L "$desktopFile" "$confHomePath""/autostart"
	    fi

	    mkdir -p "$confHomePath""/autostart"
	    cp -L "$desktopFile" "$confHomePath""/autostart"
	fi
    fi # if ! [ -f "$confHomeFile" ] || ! [ -h "$confHomeFile" ] || [ $(expr "$options" : ".*SETUP") != 0 ]; then


#    if ! [ -f "$testIconsFile" ] || ! [ -h "$testIconsFile" ] || [ $(expr "$options" : ".*SETUP") != 0 ]; then
# setup ksensors5 icons
#	echo -e "\n - SETUP: setup ksensors5 icons"

#	if [ $(expr "$options" : ".*DEBUG") != 0 ]; then
#	    echo cp -a "$iconsFilesPath""/hicolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/hicolor/32x32/apps/ksensors5.png"
#	    echo cp -a "$iconsFilesPath""/hicolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/hicolor/16x16/apps/ksensors5.png"
#	    echo cp -a "$iconsFilesPath""/locolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/locolor/32x32/apps/ksensors5.png"
#	    echo cp -a "$iconsFilesPath""/locolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/locolor/16x16/apps/ksensors5.png"

#	    echo
#	    echo cp -a "$iconsExportsPath""/hicolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/hicolor/32x32/apps/ksensors5.png"
#	    echo cp -a "$iconsExportsPath""/hicolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/hicolor/16x16/apps/ksensors5.png"
#	    echo cp -a "$iconsExportsPath""/locolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/locolor/32x32/apps/ksensors5.png"
#	    echo cp -a "$iconsExportsPath""/locolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/locolor/16x16/apps/ksensors5.png"
#	fi

#	cp -a "$iconsFilesPath""/hicolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/hicolor/32x32/apps/ksensors5.png"
#	cp -a "$iconsFilesPath""/hicolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/hicolor/16x16/apps/ksensors5.png"
#	cp -a "$iconsFilesPath""/locolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/locolor/32x32/apps/ksensors5.png"
#	cp -a "$iconsFilesPath""/locolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsFilesPath""/locolor/16x16/apps/ksensors5.png"
#
#	cp -a "$iconsExportsPath""/hicolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/hicolor/32x32/apps/ksensors5.png"
#	cp -a "$iconsExportsPath""/hicolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/hicolor/16x16/apps/ksensors5.png"
#	cp -a "$iconsExportsPath""/locolor/32x32/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/locolor/32x32/apps/ksensors5.png"
#	cp -a "$iconsExportsPath""/locolor/16x16/apps/net.sourceforge.ksensors5.png" "$iconsExportsPath""/locolor/16x16/apps/ksensors5.png"
#    fi # if ! [ -f "$testIconsFile" ] || ! [ -h "$testIconsFile" ] || [ $(expr "$options" : ".*SETUP") != 0 ]; then

fi # if [ "$confHomeFile" ] && [ "$confAppFile" ]; then

options=${options/DEBUG/}
options=${options/SETUP/}

$progFile"_debug" $options
