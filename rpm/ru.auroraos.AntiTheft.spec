%define aurora_target_version %(cat /etc/os-release | grep VERSION_ID | cut -d '=' -f2)
%define aurora_target_major_version %(echo %{aurora_target_version} | cut -f1 -d".")

Name:       ru.auroraos.AntiTheft
Summary:    Aurora OS example to demonstrate the Tensorflow Lite usage
Version:    0.1
Release:    9
License:    BSD-3-Clause
URL:        https://auroraos.ru
Source0:    %{name}-%{version}.tar.bz2

Requires:   sailfishsilica-qt5 >= 0.10.9
Requires:   qt5-qtquickcontrols-layouts
Requires:   nemo-qml-plugin-notifications-qt5
Requires:   nemo-qml-plugin-dbus-qt5
BuildRequires:  pkgconfig(auroraapp)
BuildRequires:  pkgconfig(Qt5Core)
BuildRequires:  pkgconfig(Qt5Qml)
BuildRequires:  pkgconfig(Qt5Quick)
BuildRequires:  cmake

%description
%{summary}

%prep
%autosetup

%build
%cmake -DAURORA_TARGET_MAJOR_VERSION=%{aurora_target_major_version}
%make_build

%install
%make_install

%files
%defattr(-,root,root,-)
%{_bindir}/%{name}
%defattr(644,root,root,-)
%{_datadir}/%{name}
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/86x86/apps/%{name}.png
%{_datadir}/icons/hicolor/108x108/apps/%{name}.png
%{_datadir}/icons/hicolor/128x128/apps/%{name}.png
%{_datadir}/icons/hicolor/172x172/apps/%{name}.png
