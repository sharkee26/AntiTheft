#include <auroraapp/auroraapp.h>
#include <QtQuick>

#include "sensormanager.h"

#define REGISTER_URI "ru.auroraos.AntiTheft"

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> application(
        Aurora::Application::application(argc, argv));

    application->setOrganizationName(QStringLiteral("ru.auroraos"));
    application->setApplicationName(QStringLiteral("AntiTheft"));

    qmlRegisterType<SensorManager>(
    REGISTER_URI,
    1,
    0,
    "SensorManager");

    QScopedPointer<QQuickView> view(Aurora::Application::createView());
    view->setSource(Aurora::Application::pathTo(QStringLiteral("qml/AntiTheft.qml")));
    view->show();

    return application->exec();
}