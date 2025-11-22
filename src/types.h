#pragma once
#ifndef TYPES_H
#define TYPES_H
#include <cstdint>
#include <string>
#include <QObject>
#include <QString>

enum RolesEnum {
    PackageRole = Qt::UserRole + 1,
    VersionRole,
    TypeRole,
    MajorRole,
    MinorRole,
    PatchRole,
    StatusRole
};

enum TypeEnum {
    Main,
    Dev,
    Peer,
    Optional
};

enum StatusEnum {
    Syncing,
    Fetched,
    Latest
};

struct ListData {
    QString package_qstr;
    QString version_qstr;
    TypeEnum type_enum;
    QString major_qstr;
    QString minor_qstr;
    QString patch_qstr;
    StatusEnum status_enum;
};

enum class SymbolEnum : std::uint8_t {
    none,
    caret,
    tilde,
    lt,
    lte
};

struct SemCtx {
    std::string tags[4];
    SymbolEnum symbol{};
    std::uint8_t index{};
};

#endif // TYPES_H
