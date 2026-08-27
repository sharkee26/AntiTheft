import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: sensorsPage
    objectName: "sensorsPage"
    allowedOrientations: Orientation.All

    property var sensorManager

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        VerticalScrollDecorator {}

        Column {
            id: content
            width: parent.width

            PageHeader {
                title: qsTr("Датчики")
            }

            Column {
                width: parent.width
                spacing: Theme.paddingMedium
                anchors {
                    left: parent.left
                    right: parent.right
                    margins: Theme.paddingLarge
                }

                SectionHeader {
                    text: qsTr("Статус")
                }

                Label {
                    width: parent.width
                    text: sensorManager.running
                          ? qsTr("Мониторинг активен")
                          : qsTr("Мониторинг выключен")
                    color: sensorManager.running ? Theme.highlightColor : Theme.secondaryColor
                }

                Label {
                    width: parent.width
                    text: qsTr("Threat score: ") + sensorManager.threatScore.toFixed(3)
                }

                SectionHeader {
                    text: qsTr("Акселерометр")
                }

                Label {
                    width: parent.width
                    text: "X: " + sensorManager.accelX.toFixed(2)
                          + "  Y: " + sensorManager.accelY.toFixed(2)
                          + "  Z: " + sensorManager.accelZ.toFixed(2)
                }

                SectionHeader {
                    text: qsTr("Гироскоп")
                }

                Label {
                    width: parent.width
                    text: "X: " + sensorManager.gyroX.toFixed(2)
                          + "  Y: " + sensorManager.gyroY.toFixed(2)
                          + "  Z: " + sensorManager.gyroZ.toFixed(2)
                }

                SectionHeader {
                    text: qsTr("Освещённость")
                }

                Label {
                    width: parent.width
                    text: sensorManager.light
                }

                SectionHeader {
                    text: qsTr("Датчик приближения")
                }

                Label {
                    width: parent.width
                    text: sensorManager.proximity
                          ? qsTr("Рядом есть объект")
                          : qsTr("Объект отсутствует")
                }
            }
        }
    }
}
