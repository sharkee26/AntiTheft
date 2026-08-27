import QtQuick 2.0
import Sailfish.Silica 1.0
import Nemo.Notifications 1.0
import Nemo.DBus 2.0
import Nemo.Configuration 1.0
import ru.auroraos.AntiTheft 1.0

Page {
    id: mainPage
    objectName: "mainPage"
    allowedOrientations: Orientation.All

    SensorManager {
        id: sensorManager

        onTheftDetected: {
            alarmNotification.publish()
            lockScreenDBus.call("req_tklock_mode_change", ["locked"])
        }
    }

    Notification {
        id: alarmNotification
        appName: qsTr("AntiTheft")
        summary: qsTr("Обнаружена подозрительная активность")
        body: qsTr("Похоже на попытку похищения устройства. Экран заблокирован.")
        urgency: Notification.Critical
        expireTimeout: 0
    }

    ConfigurationValue {
        id: sensitivityConfig
        key: "/apps/ru.auroraos.AntiTheft/sensitivity"
        defaultValue: 5
    }

    Component.onCompleted: {
        sensorManager.sensitivity = sensitivityConfig.value
    }

    Connections {
        target: sensorManager
        onSensitivityChanged: sensitivityConfig.value = sensorManager.sensitivity
    }

    DBusInterface {
        id: lockScreenDBus
        service: "com.nokia.mce"
        path: "/com/nokia/mce/request"
        iface: "com.nokia.mce.request"
        bus: DBus.SystemBus
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: Math.max(mainPage.height, header.height + (alarmBanner.visible ? alarmBanner.height : 0) + Theme.paddingLarge * 4)

        PullDownMenu {
            MenuItem {
                text: qsTr("Датчики")
                onClicked: pageStack.push(Qt.resolvedUrl("SensorsPage.qml"), { sensorManager: sensorManager })
            }
            MenuItem {
                text: qsTr("Модель")
                onClicked: pageStack.push(Qt.resolvedUrl("ModelPage.qml"), { sensorManager: sensorManager })
            }
        }

        PageHeader {
            id: header
            title: qsTr("AntiTheft")
        }

        Rectangle {
            id: alarmBanner
            anchors {
                top: header.bottom
                left: parent.left
                right: parent.right
                margins: Theme.paddingLarge
            }
            height: visible ? alarmColumn.height + 2 * Theme.paddingMedium : 0
            visible: sensorManager.alarmActive
            color: Theme.errorColor
            opacity: 0.92
            radius: Theme.paddingSmall

            Behavior on height { NumberAnimation { duration: 150 } }

            Column {
                id: alarmColumn
                width: parent.width - 2 * Theme.paddingMedium
                anchors.centerIn: parent
                spacing: Theme.paddingSmall

                Label {
                    width: parent.width
                    wrapMode: Text.Wrap
                    horizontalAlignment: Text.AlignHCenter
                    color: Theme.primaryColor
                    font.bold: true
                    text: qsTr("⚠ Обнаружена подозрительная активность")
                }

                Button {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: qsTr("Это я, остановить тревогу")
                    onClicked: sensorManager.dismissAlarm()
                }
            }
        }

        Column {
            anchors.centerIn: parent
            spacing: Theme.paddingLarge

            Item {
                id: powerButton
                anchors.horizontalCenter: parent.horizontalCenter

                width: Math.min(mainPage.width, mainPage.height) * 0.5
                height: width

                property bool pressed: buttonMouseArea.pressed

                scale: pressed ? 0.96 : 1.0
                Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutQuad } }

                Rectangle {
                    anchors.fill: parent
                    radius: width / 2
                    color: sensorManager.alarmActive
                           ? Theme.errorColor
                           : (sensorManager.running ? Theme.highlightColor : Theme.secondaryColor)
                    opacity: 0.9

                    Behavior on color { ColorAnimation { duration: 200 } }

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: Theme.paddingSmall
                        radius: width / 2
                        color: "transparent"
                        border.width: 2
                        border.color: Theme.rgba(Theme.primaryColor, 0.25)
                    }

                    Label {
                        anchors.centerIn: parent
                        text: sensorManager.running ? qsTr("ВКЛ") : qsTr("ВЫКЛ")
                        font.pixelSize: Theme.fontSizeHuge
                        font.bold: true
                        color: Theme.primaryColor
                    }
                }

                MouseArea {
                    id: buttonMouseArea
                    anchors.fill: parent
                    onClicked: {
                        if (sensorManager.running)
                            sensorManager.stop()
                        else
                            sensorManager.start()
                    }
                }
            }

            Label {
                id: statusLabel
                anchors.horizontalCenter: parent.horizontalCenter
                color: Theme.secondaryColor
                text: sensorManager.running
                      ? qsTr("Мониторинг включён")
                      : qsTr("Мониторинг выключён")
            }
        }
    }
}
