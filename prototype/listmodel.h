#ifndef LISTMODEL_H
#define LISTMODEL_H

#include <QAbstractListModel>

class ListModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        PackageRole = Qt::UserRole + 1,
        VersionRole,
        DependencyRole,
        StatusRole,
        MajorRole,
        MinorRole,
        PatchRole,
        NoticeRole,
        FinishedRole
    };

    enum DependencyEnum {
        MAIN,
        DEV,
        PEER,
        OPT
    };

    enum StatusEnum {
        SYNC,
        WARN,
        ERR,
        OUT,
        OK
    };

    struct Data {
        QString package_str;
        QString version_str;
        DependencyEnum dependency_enum;
        StatusEnum status_enum;
        QString major_str;
        QString minor_str;
        QString patch_str;
        QString notice_str;
        bool finished_bool;
    };

    // explicit ListModel(QObject *parent = nullptr);

    static ListModel& instance(QObject *parent = nullptr) {
        static ListModel instance(parent);
        return instance;
    }

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Data getRow(int index);
    QHash<int, QByteArray> roleNames() const override;

public slots:
    void addData(const Data &data); //Data data = { "id1", "First Name", "Last Name" }; // model.addData(data);
    void removeData(int index);
    void setData(int index, const Data &data);
    void reset();

private:
    QList<Data> m_data;
    explicit ListModel(QObject *parent = nullptr) : QAbstractListModel(parent) {}  // Private constructor
    ListModel(const ListModel&) = delete;  // Prevent copy
    void operator=(const ListModel&) = delete;  // Prevent assignment
};

#endif // LISTMODEL_H
