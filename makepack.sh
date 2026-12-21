#!/bin/bash

progName="ksensors6"
progVers="-0.0.4"
progBuild="-1"
progDate=$(date '+%Y-%m-%d')

progMake=$0
action=$1
progMakeDir=$(dirname $progMake)
cd $progMakeDir
progMakeDir=$(pwd)

echo $progMakeDir $progMake $action

cd $progMakeDir

if [ -d "src" ]; then
    mkdir -p package/rpm package/flatpak
fi

if [ -d "package" ] && [ -d "src" ]; then
# CREATING THE RPM PACKAGE

    if [ "$action" == "BUILD-RPM" ]; then
	echo -e "\nBUILD-RPM"

	./makechangelog.sh
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; exit 1; fi

	cd ..
	pwd

	read -n 1 -s -r -p "Press any key to continue (TAR SRC RPM)"

	tar --exclude=package -jcvf "$progName""$progVers""$progBuild".tar.bz2 ksensors6
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	read -n 1 -s -r -p "Press any key to continue (TAR SPEC RPM)"
	echo

# set up ksensors6 source code
	cp "$progName""$progVers""$progBuild".tar.bz2 ~/rpmbuild/SOURCES/
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	cp "$progName/ChangeLog" ~/rpmbuild/SOURCES/
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	cd ~/rpmbuild/SOURCES/
	pwd

# unpack the ksensors6 rpm spec file
	tar -jxvf "$progName""$progVers""$progBuild".tar.bz2 "*.spec"
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	read -n 1 -s -r -p "Press any key to continue (BUILD RPM)"

# create the rpm package for qt 6 and kde 6
	rpmbuild -ba ksensors6/ksensors6.spec
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	read -n 1 -s -r -p "Press any key to continue (CREATE RPM)"

	cd $progMakeDir
	pwd

	cp ~/rpmbuild/RPMS/x86_64/"$progName""$progVers""$progBuild".*\.rpm package/rpm/
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	echo "package/rpm/"
	ls -alt package/rpm/

    elif [ "$action" == "BUILD-FLATPAK" ]; then
	echo -e "\nBUILD-FLATPAK"

	pwd

	read -n 1 -s -r -p "Press any key to continue (BUILD FLATPAK)"

# remove cmake cache
	rm -rf CMakeFiles CMakeCache.txt .cmake build locale src/CMakeFiles


# remove flatpak cache
	rm -rf flatpak/build flatpak/export .flatpak-builder

# compiling the flatpak package for qt 6 and kde 6
	flatpak-builder flatpak/build ksensors6.yaml --force-clean
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	read -n 1 -s -r -p "Press any key to continue (CREATE FLATPAK)"

# export compiling the flatpak package
	flatpak build-export flatpak/export flatpak/build
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

# create the flatpak package for qt 6 and kde 6
	flatpak build-bundle --runtime-repo=https://flathub.org/repo/flathub.flatpakrepo flatpak/export package/flatpak/ksensors6.flatpak net.sourceforge.ksensors6
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; fi

	echo "package/flatpak/"
	ls -alt package/flatpak/


# remove flatpak cache
	rm -rf flatpak/build flatpak/export .flatpak-builder

    elif [ "$action" == "TAR" ]; then
	echo -e "\nTAR"

	pwd

	./makechangelog.sh
	if [ "$?" == "0" ]; then echo "OK"; else echo "KO"; exit 1; fi

	read -n 1 -s -r -p "Press any key to continue (TAR)"

	rm -rf CMakeFiles CMakeCache.txt .cmake build locale src/CMakeFiles

	rm -rf flatpak/build flatpak/export .flatpak-builder

	cd ..

	tar --exclude=package -jcvf "$progName""$progVers""$progBuild".tar.bz2 ksensors6

	tar -jcvf "$progName""$progVers"_"$progDate".tar.bz2 ksensors6
    fi
else # if [ -d "package" ] && [ -d "src" ]; then
    pwd
    echo -e "\nNo 'src' directory found in current directory"
fi
