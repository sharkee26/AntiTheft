import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: modelPage
    objectName: "modelPage"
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
                title: qsTr("Модель")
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
                    text: qsTr("Чувствительность")
                }

                Slider {
                    id: sensitivitySlider
                    width: parent.width
                    minimumValue: 1
                    maximumValue: 10
                    stepSize: 1
                    value: sensorManager.sensitivity

                    valueText: {
                        if (value <= 3) return qsTr("Низкая")
                        if (value <= 7) return qsTr("Средняя")
                        return qsTr("Высокая")
                    }

                    onValueChanged: sensorManager.sensitivity = value
                }

                Label {
                    width: parent.width
                    wrapMode: Text.Wrap
                    font.pixelSize: Theme.fontSizeExtraSmall
                    color: Theme.secondaryColor
                    text: qsTr("Ниже — меньше ложных тревог, но реакция медленнее. Выше — реагирует быстрее, но выше риск ложного срабатывания.")
                }

                SectionHeader {
                    text: qsTr("Признаки для TensorFlow")
                }

                Label {
                    width: parent.width
                    wrapMode: Text.Wrap
                    font.pixelSize: Theme.fontSizeExtraSmall
                    color: Theme.secondaryColor
                    text: sensorManager.features
                }
            }
        }
    }
}
