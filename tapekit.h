// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTemporaryDir>

namespace TapeKit {
// One request owns its temporary files. Move the entire result directory into
// application storage before destroying the request to retain an edition.
class Import final {
    QTemporaryDir stage;
    QProcess child;
public:
    explicit Import(const QString &parentDirectory)
        : stage(QDir(parentDirectory).filePath("import-XXXXXX")) {}
    ~Import() {
        if (child.state() != QProcess::NotRunning) {
            child.kill();
            child.waitForFinished();
        }
    }
    Import(const Import &) = delete;
    Import &operator=(const Import &) = delete;
    QProcess *process() { return &child; }
    QString directory() const { return stage.path(); }

    // Supply trusted absolute paths to the bundled Node runtime and reader.
    // Connect finished and errorOccurred before invoking start().
    bool start(const QString &runtime, const QString &reader, const QString &source) {
        if (!stage.isValid() || child.state() != QProcess::NotRunning ||
            !QDir::isAbsolutePath(runtime) || !QDir::isAbsolutePath(reader) ||
            !QDir::isAbsolutePath(source) || QDir::fromNativeSeparators(source).startsWith("//"))
            return false;
        auto env = QProcessEnvironment::systemEnvironment();
        for (const auto &key : env.keys())
            if (key.startsWith("NODE_", Qt::CaseInsensitive)) env.remove(key);
        child.setProcessEnvironment(env);
        child.setWorkingDirectory(stage.path());
        child.start(runtime, {reader, source, stage.path()});
        return true;
    }
    QJsonObject result() const {
        if (!stage.isValid() || child.state() != QProcess::NotRunning ||
            child.exitStatus() != QProcess::NormalExit || child.exitCode() != 0) return {};
        QFile data(stage.filePath("tape.json"));
        if (!data.open(QIODevice::ReadOnly) || data.size() > 32*1024*1024) return {};
        return QJsonDocument::fromJson(data.readAll()).object();
    }
};
}
