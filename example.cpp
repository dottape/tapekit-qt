#include "tapekit.h"
#include <QCoreApplication>
#include <QDebug>
#include <QFileInfo>

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    const auto args = app.arguments();
    if (args.size() != 4) {
        qWarning() << "Usage: inspect-tape NODE IMPORT.MJS FILE.tape";
        return 2;
    }
    TapeKit::Import task(QDir::tempPath());
    if (!task.start(QFileInfo(args.at(1)).absoluteFilePath(),
                    QFileInfo(args.at(2)).absoluteFilePath(),
                    QFileInfo(args.at(3)).absoluteFilePath())) return 1;
    if (!task.process()->waitForFinished(60000)) return 1;
    const auto tape = task.result();
    if (tape.isEmpty()) return 1;
    qInfo() << tape["title"].toString() << tape["capacityMs"].toInt();
    return 0;
}
