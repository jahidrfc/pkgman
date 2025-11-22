#pragma once
#ifndef LISTMODEL_H
#define LISTMODEL_H
#include <QList>
#include <QAbstractListModel>
#include "types.h"

class ListModel: public QAbstractListModel {
    Q_OBJECT

public:
    static ListModel& instance(QObject *parent = nullptr) {
        static ListModel instance(parent);
        return instance;
    }

    std::int32_t rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, const std::int32_t role = Qt::DisplayRole) const override;
    ListData getRow(const std::int32_t index);
    QHash<std::int32_t, QByteArray> roleNames() const override;

public slots:
    void addData(const ListData &data); //Data data = { "id1", "First Name", "Last Name" }; // model.addData(data);
    void removeData(const std::int32_t index);
    void setData(const std::int32_t index, const ListData &data);
    void setStatus(const std::int32_t index, const StatusEnum status_enum);
    void setVersions(const std::int32_t index, const QString major, const QString minor, const QString patch);
    void reset();

private:
    QList<ListData> m_data;
    explicit ListModel(QObject *parent = nullptr) : QAbstractListModel(parent) {}  // Private constructor
    ListModel(const ListModel&) = delete;  // Prevent copy
    void operator=(const ListModel&) = delete;  // Prevent assignment
};

#endif // LISTMODEL_H
