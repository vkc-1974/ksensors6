# %%global file_version 0.0.1_2025-02-22
# %%global version %%(echo %%file_version | sed -e 's/_\\([0-9]\\{4\\}-[0-9]\\{2\\}-[0-9]\\{2\\}\\)/^\\1/; s/\\([0-9]\\{4\\}\\)-\\([0-9]\\{2\\}\\)-\\([0-9]\\{2\\}\\)/\\1\\2\\3/')
%global file_version 0.0.4-1
%global file_release %(echo %file_version | sed -e 's/\\(.*\\)\\(-\\)\\([0-9]\\{1,\\}\\)/\\3/')
%global file_autorelease %autorelease
%global version %(echo %file_version | sed -e 's/\\(.*\\)\\(-\\)\\([0-9]\\{1,\\}\\)/\\1/')
%global release %(echo %file_autorelease | sed -e 's/\\(.*\\)\\(\\.\\)\\(.*\\)/%file_release\\2\\3/')
%global package_version %file_version

Name:           ksensors6
Version:        %version
# Release:        %%autorelease
Release:        %release
Summary:        Front-end for lm-sensors and hddtemp
Provides:       ksensors5 = %{version}-%{release}
Obsoletes:      ksensors5 < %{version}-%{release}

Group:          System
License:        GPL-2.0-or-later
# Original project: https://sourceforge.net/projects/ksensors5/
URL:            https://github.com/vkc-1974/ksensors6
Source:         %{name}-%{file_version}.tar.bz2
Source1:        ChangeLog

BuildRequires:  appstream
BuildRequires:  cmake
BuildRequires:  cmake(KF6CoreAddons)
BuildRequires:  cmake(KF6DBusAddons)
BuildRequires:  cmake(KF6I18n)
BuildRequires:  cmake(KF6WidgetsAddons)
BuildRequires:  cmake(KF6WindowSystem)
BuildRequires:  cmake(KF6XmlGui)
BuildRequires:  cmake(KF6StatusNotifierItem)
BuildRequires:  cmake(Qt6Charts)
BuildRequires:  cmake(Qt6Core)
BuildRequires:  cmake(Qt6Gui)
BuildRequires:  cmake(Qt6Multimedia)
BuildRequires:  cmake(Qt6Widgets)
BuildRequires:  desktop-file-utils
BuildRequires:  extra-cmake-modules
BuildRequires:  gcc-c++
BuildRequires:  gettext
BuildRequires:  hddtemp
BuildRequires:  lm_sensors-devel
Requires:       hicolor-icon-theme
Requires:       kde-filesystem

%description
ksensors6 is a lmsensors and hddtemp frontend for Qt6 and KDE Frameworks 6.

It is a clone of ksensors5 with Qt5/KDE5 support removed.

%prep
%autosetup -p1 -n %{name}
cp %{SOURCE1} ChangeLog

%build
%cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo
%cmake_build

%install
%cmake_install
%find_lang %{name} --with-qt

%check
desktop-file-validate %{buildroot}%{_kf6_datadir}/applications/%{name}.desktop

%files -f %{name}.lang
%license COPYING
%doc AUTHORS README ChangeLog
%{_bindir}/ksensors6
%{_docdir}/HTML/en/%{name}/index.docbook
%{_kf6_datadir}/%{name}/
%{_kf6_datadir}/applications/%{name}.desktop
%{_kf6_datadir}/kxmlgui5/%{name}/
%{_kf6_datadir}/icons/hicolor/*/apps/%{name}.png
%{_kf6_datadir}/icons/locolor/*/apps/%{name}.png
%{_kf6_sysconfdir}/xdg/autostart/%{name}.desktop

%changelog
%include %{_sourcedir}/ChangeLog
