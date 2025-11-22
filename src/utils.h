#pragma once
#ifndef UTILS_H
#define UTILS_H
#include <QString>
#include <QFile>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "listmodel.h"
#include "networker.h"
#include "types.h"

inline std::int64_t semverCMP(
    const std::vector<SemCtx> &sem_vec,
    const std::size_t a,
    const std::size_t b,
    const std::uint8_t index
    ) {
    if (sem_vec[a].tags[index].empty()) {
        return static_cast<std::int64_t>(a);
    } else if (sem_vec[b].tags[index].empty()) {
        return static_cast<std::int64_t>(b);
    }
    const std::uint64_t tag_a = std::stoull(sem_vec[a].tags[index]);
    const std::uint64_t tag_b = std::stoull(sem_vec[b].tags[index]);
    if (tag_a > tag_b) {
        return static_cast<std::int64_t>(a);
    } else if (tag_b > tag_a) {
        return static_cast<std::int64_t>(b);
    }
    return static_cast<std::int64_t>(-1);
}

inline SemCtx semverParser(
    const std::string &version
    ) {
    std::vector<SemCtx> sem_vec(1);
    for (std::size_t i = 0; i < version.length(); ++i) {
        const char c = version[i];
        switch (c) {
        case '^': {
            sem_vec.back().symbol = SymbolEnum::caret;
            break;
        }
        case '~': {
            sem_vec.back().symbol = SymbolEnum::tilde;
            break;
        }
        case '<': {
            sem_vec.back().symbol = SymbolEnum::lt;
            break;
        }
        case '.': {
            ++sem_vec.back().index;
            break;
        }
        case '-': {
            if (version[i - 1] == ' ' || version[i + 1] == ' ') {
                sem_vec.emplace_back();
            } else if (sem_vec.back().index == 3) {
                sem_vec.back().tags[sem_vec.back().index].push_back(c);
            } else {
                sem_vec.back().index = 3;
            }
            break;
        }
        case '|': {
            if (version[i - 1] == '|') {
                sem_vec.emplace_back();
            }
            break;
        }
        case ' ': {
            break;
        }
        case '=': {
            if (version[i - 1] == '<') {
                sem_vec.back().symbol = SymbolEnum::lte;
            }
            break;
        }
        case '>':
        case '*': {
            return sem_vec.back();
        }
        case 'x': {
            if (sem_vec.back().index == 0) {
                return sem_vec.back();
            }
            break;
        }
        case 'l': {
            if (sem_vec.back().index != 3) {
                return sem_vec.back();
            }
            break;
        }
        default: {
            sem_vec.back().tags[sem_vec.back().index].push_back(c);
            break;
        }
        }
    }
    for (std::size_t i = 1; i < sem_vec.size(); ++i) {
        if (sem_vec[i].tags[0].empty()) {
            return sem_vec[i];
        }
        switch (sem_vec[i].symbol) {
        case SymbolEnum::caret: {
            sem_vec[i].tags[1].clear();
            sem_vec[i].tags[2].clear();
            break;
        }
        case SymbolEnum::tilde: {
            sem_vec[i].tags[2].clear();
            break;
        }
        case SymbolEnum::lt: {
            if (!sem_vec[i].tags[2].empty() && sem_vec[i].tags[2] != "0") {
                std::uint64_t n = std::stoull(sem_vec[i].tags[2]);
                if (n != 0) {
                    sem_vec[i].tags[2] = std::to_string(--n);
                }
            } else if (!sem_vec[i].tags[1].empty() && sem_vec[i].tags[1] != "0") {
                std::uint64_t n = std::stoull(sem_vec[i].tags[1]);
                if (n != 0) {
                    sem_vec[i].tags[1] = std::to_string(--n);
                }
            } else if (sem_vec[i].tags[0] != "0") {
                std::uint64_t n = std::stoull(sem_vec[i].tags[0]);
                if (n != 0) {
                    sem_vec[i].tags[0] = std::to_string(--n);
                }
            }
            break;
        }
        case SymbolEnum::lte: {
            if (sem_vec[i].tags[2].empty()) {
                sem_vec[i].tags[2] = '0';
            }
            if (sem_vec[i].tags[1].empty()) {
                sem_vec[i].tags[1] = '0';
            }
            break;
        }
        default: {
            break;
        }
        }
        sem_vec[i].symbol = SymbolEnum::none;
    }
    if (sem_vec.size() == 1) {
        return sem_vec.back();
    }
    std::size_t ci{0};
    for (std::size_t i = 1; i < sem_vec.size(); ++i) {
        std::int64_t cx;
        if ((cx = semverCMP(sem_vec, ci, i, 0)) == -1) {
            if ((cx = semverCMP(sem_vec, ci, i, 1)) == -1) {
                if ((cx = semverCMP(sem_vec, ci, i, 2)) == -1) {}
            }
        }
        if (cx != -1) {
            ci = cx;
        }
    }
    return sem_vec[ci];
}

inline void inputStreamProcessor(QString &path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    const QByteArray content = file.readAll();
    file.close();
    const QJsonObject obj = QJsonDocument::fromJson(content).object();
    const QString deps_arr[4] = {
        "dependencies",
        "devDependencies",
        "peerDependencies",
        "optionalDependencies"
    };
    ListModel& list_model = ListModel::instance();
    list_model.reset();
    NetWorker *worker = new NetWorker();

    for (std::uint8_t i = 0; i < 4; ++i) {
        if (obj.contains(deps_arr[i])) {
            const QJsonObject deps_obj = obj[deps_arr[i]].toObject();
            const QStringList keys = deps_obj.keys();
            for (std::uint64_t j = 0; j < keys.size(); ++j) {
                const QString package = keys[j];
                const QString version = deps_obj[package].toString();
                const SemCtx semCtx = semverParser(version.toStdString());
                const StatusEnum status = semCtx.tags[0].empty() ? Latest : Syncing;
                const std::int32_t index = list_model.rowCount();
                list_model.addData({
                    .package_qstr = package,
                    .version_qstr = version,
                    .type_enum = static_cast<TypeEnum>(i),
                    .major_qstr = "",
                    .minor_qstr = "",
                    .patch_qstr = "",
                    .status_enum = status
                });
                if (status == Syncing) {
                    worker->fetch(package,index);
                }
            }
        }
    }
}

inline void versionHistoryProcessor(const QByteArray &data, const std::int32_t index) {
    const QJsonObject obj = QJsonDocument::fromJson(data).object();
    ListModel& list_model = ListModel::instance();
    const SemCtx px = semverParser(list_model.getRow(index).version_qstr.toStdString());
    const SemCtx lx = semverParser(obj["tags"].toObject()["latest"].toString().toStdString());
    const QJsonArray versions = obj["versions"].toArray();
    if ((px.tags[0] == lx.tags[0] && px.tags[1] == lx.tags[1] && px.tags[2] == lx.tags[2]) || (versions.size() == 1)) {
        list_model.setStatus(index, Latest);
    }
    const QString major = versions[0]["version"].toString();
    QString minor{""};
    QString patch{""};
    // qInfo() << obj["tags"].toObject()["latest"].toString().toStdString();
    qInfo() << obj["name"].toString().toStdString() << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>";

    for (std::uint64_t i = 1; i < versions.size(); ++i) {
        const QString version = versions[i]["version"].toString();
        qInfo() << version;
        // const SemCtx vx = semverParser(version.toStdString()); //error
        // if (vx.tags[0] >= px.tags[0]) {
        //     if (px.tags[0] == vx.tags[0]) {
        //         if (px.tags[1] == vx.tags[1]) {
        //             if (patch.isEmpty() && vx.tags[2] > px.tags[2]) {
        //                 patch = version;
        //             }
        //         } else {
        //             if (minor.isEmpty() && vx.tags[1] > px.tags[1]) {
        //                 minor = version;
        //             }
        //         }
        //     }
        // } else {
        //     break;
        // }
    }
        qInfo() << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<";

    if (!major.isEmpty() || !minor.isEmpty() || !patch.isEmpty()) {
     list_model.setVersions(index, major, minor, patch);
    }
}

#endif // UTILS_H
