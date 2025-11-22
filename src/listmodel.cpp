#include "listmodel.h"
#include "types.h"

int ListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_data.count();
}

QVariant ListModel::data(const QModelIndex &index, const std::int32_t role) const {
    if (!index.isValid()) {
        return QVariant();
    }
    const ListData &data = m_data[index.row()];
    switch (role) {
    case PackageRole: {
        return data.package_qstr;
    }
    case TypeRole: {
        return data.type_enum;
    }
    case MajorRole: {
        return data.major_qstr;
    }
    case MinorRole: {
        return data.minor_qstr;
    }
    case PatchRole: {
        return data.patch_qstr;
    }
    case StatusRole: {
        return data.status_enum;
    }
    default: {
        return QVariant();
    }
    }
}

ListData ListModel::getRow(const std::int32_t index)
{
    const ListData data = m_data[index];
    return data;
}

QHash<std::int32_t, QByteArray> ListModel::roleNames() const {
     QHash<std::int32_t, QByteArray> roles;
    roles[PackageRole] = "package_qstr";
     roles[TypeRole] = "type_enum";
    roles[MajorRole] = "major_qstr";
     roles[MinorRole] = "minor_qstr";
    roles[PatchRole] = "patch_qstr";
    roles[StatusRole] = "status_enum";
     return roles;
}

void ListModel::addData(const ListData &data)
{
    beginInsertRows(QModelIndex(), rowCount(),rowCount());
    m_data << data;
    endInsertRows();
}

void ListModel::removeData(const std::int32_t index)
{
    if (index < 0 || index >= m_data.count()) {
        return;
    }
    beginRemoveRows(QModelIndex(), index, index);
    m_data.removeAt(index);
    endRemoveRows();
}

void ListModel::setData(const std::int32_t index, const ListData &data) {
    if (index < 0 || index >= m_data.count()) {
        return;
    }
    m_data[index] = data;
    emit dataChanged(this->index(index), this->index(index), {
        PackageRole,
               TypeRole,
MajorRole,
MinorRole,
PatchRole,
StatusRole
    });
}

void ListModel::setStatus(const std::int32_t index, const StatusEnum status_enum) {
    if (index < 0 || index >= m_data.count()) {
        return;
    }
    m_data[index].status_enum = status_enum;
    emit dataChanged(this->index(index), this->index(index), {StatusRole});
}

void ListModel::setVersions(const std::int32_t index, const QString major, const QString minor, const QString patch) {
    if (index < 0 || index >= m_data.count()) {
        return;
    }
    m_data[index].major_qstr = major;
    m_data[index].minor_qstr = minor;
    m_data[index].patch_qstr = patch;
    m_data[index].status_enum = Fetched;
    emit dataChanged(this->index(index), this->index(index), {
        MajorRole,
                                                                 MinorRole,
                                                                 PatchRole,
                                                                 StatusRole
    });
}

void ListModel::reset()
{
    beginResetModel();
    m_data.clear();
    endResetModel();
}
