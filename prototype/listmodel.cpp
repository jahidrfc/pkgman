// ListModel.cpp
#include "listmodel.h"

// ListModel::ListModel(QObject *parent)
//     : QAbstractListModel(parent)
// {
// }

int ListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_data.count();
}

QVariant ListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) {
        return QVariant();
    }
    const Data &data = m_data[index.row()];
    switch (role) {
        case PackageRole: {
            return data.package_str;
        }
        case VersionRole: {
            return data.version_str;
        }
        case DependencyRole: {
            return data.dependency_enum;
        }
        case StatusRole: {
            return data.status_enum;
        }
        case MajorRole: {
            return data.major_str;
        }
        case MinorRole: {
            return data.minor_str;
        }
        case PatchRole: {
            return data.patch_str;
        }
        case NoticeRole: {
            return data.notice_str;
        }
        case FinishedRole: {
            return data.finished_bool;
        }
        default: {
            return QVariant();
        }
    }
}

ListModel::Data ListModel::getRow(int index)
{
    const Data data = m_data[index];
    return data;
}

QHash<int, QByteArray> ListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[PackageRole] = "package_str";
    roles[VersionRole] = "version_str";
    roles[DependencyRole] = "dependency_enum";
    roles[StatusRole] = "status_enum";
    roles[MajorRole] = "major_str";
    roles[MinorRole] = "minor_str";
    roles[PatchRole] = "patch_str";
    roles[NoticeRole] = "notice_str";
    roles[FinishedRole] = "finished_bool";
    return roles;
}

void ListModel::addData(const Data &data)
{
    beginInsertRows(QModelIndex(), rowCount(),rowCount());
    m_data << data;
    endInsertRows();
}


void ListModel::removeData(int index)
{
    if (index < 0 || index >= m_data.count()) {
        return;
    }
    beginRemoveRows(QModelIndex(), index, index);
    m_data.removeAt(index);
    endRemoveRows();
}

void ListModel::setData(int index, const Data &data)
{
    if (index < 0 || index >= m_data.count()) {
        return;
    }
    m_data[index] = data;
    emit dataChanged(this->index(index), this->index(index), {PackageRole,
                                                              VersionRole,
                                                              DependencyRole,
                                                              StatusRole,
                                                              MajorRole,
                                                              MinorRole,
                                                              PatchRole,
                                                              NoticeRole,
                                                              FinishedRole});
}

void ListModel::reset()
{
    beginResetModel();
    m_data.clear();
    endResetModel();
}
