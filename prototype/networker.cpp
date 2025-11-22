#include "networker.h"


NetWorker::NetWorker(QObject *parent)
    : QObject{parent}
{

}

void NetWorker::getPackage(QString package_name, int index, QVariant qv)
{
    qInfo() <<"Getting from server using" << package_name << index << "\n";
    QNetworkRequest request = QNetworkRequest(QUrl(Constants::getBaseUrl(package_name)));
    request.setRawHeader("Accept",Constants::getAcceptHeader());
    QNetworkReply *reply = manager.get(request);
    reply->setProperty("element_index",QVariant(index));
    reply->setProperty("ret_qrv",qv);
    QObject::connect(reply, &QNetworkReply::finished, this, &NetWorker::finished);
}

void NetWorker::finished()
{
    qDebug() << "finished";

    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    QByteArray reply_data = reply->readAll();

    int element_index = std::stoi(reply->property("element_index").toString().toStdString());
    Constants::RetData rd = (reply->property("ret_qrv")).value<Constants::RetData>();
    qInfo() << rd.ver;
    ListModel& custardModel = ListModel::instance();
    ListModel::Data data = custardModel.getRow(element_index);
    std::string package_version(data.version_str.toStdString());

    rapidjson::Document d;
    d.Parse(reply_data);

    int glb_minor=0, glb_patch=0;
    std::string major_str("-"), minor_str("-"), patch_str("-");
    ListModel::StatusEnum status_enum = ListModel::StatusEnum::OUT;
    std::string notice_str("");
    std::string src_ver(rd.ver);

    if (d.HasMember("dist-tags") && d.HasMember("versions") && d["dist-tags"].IsObject() && d["versions"].IsObject()) {
        std::string dist_ver = d["dist-tags"]["latest"].GetString();
        Constants::SemverData src_smd = Constants::getSemver(src_ver);
        Constants::SemverData dist_smd = Constants::getSemver(dist_ver);
        if (!src_smd.success || !dist_smd.success) {
            status_enum = ListModel::StatusEnum::ERR;
            goto net_ret;
        }
        if (rd.flag == Constants::FLAGS::FIXED_VER && Constants::IsEqualSemver(src_smd,dist_smd)) {
            status_enum = ListModel::StatusEnum::OK;
            goto net_ret;
        } else {
            if (dist_smd.major > src_smd.major) {
                rd.ver = dist_ver;
                Constants::setSemantics(rd);
                major_str = rd.ver;
            }

            for (rapidjson::Value::ConstMemberIterator itr = d["versions"].MemberBegin(); itr != d["versions"].MemberEnd(); ++itr) {
                std::string itr_ver = itr->name.GetString();
                if (itr_ver == src_ver && itr->value.HasMember("deprecated")) {
                    status_enum = ListModel::StatusEnum::WARN;
                    notice_str = itr->value["deprecated"].GetString();
                    continue;
                }
                Constants::SemverData itr_smd = Constants::getSemver(itr_ver);
                if (!itr_smd.success) {
                    status_enum = ListModel::StatusEnum::ERR;
                    goto net_ret;
                }

                if (itr_smd.major == src_smd.major && itr_smd.minor > src_smd.minor && itr_smd.minor > glb_minor) {
                    glb_minor = itr_smd.minor;
                    rd.ver = itr_ver;
                    Constants::setSemantics(rd);
                    minor_str = rd.ver;
                } else if (itr_smd.major == src_smd.major && itr_smd.minor == src_smd.minor && itr_smd.patch > src_smd.patch && itr_smd.patch > glb_patch) {
                    glb_patch = itr_smd.patch;
                    rd.ver = itr_ver;
                    Constants::setSemantics(rd);
                    patch_str = rd.ver;
                }
            }
        }
    } else {
        status_enum = ListModel::StatusEnum::ERR;
        goto net_ret;
    }

net_ret:
    custardModel.setData(
        element_index, ListModel::Data {
            data.package_str,
            data.version_str,
            data.dependency_enum,
            status_enum,
            major_str.c_str(),
            minor_str.c_str(),
            patch_str.c_str(),
            notice_str.c_str(),
            true
        });

    reply->deleteLater();
}
