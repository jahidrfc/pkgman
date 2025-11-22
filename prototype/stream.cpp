#include "stream.h"

void Stream::streamFileContext(std::string fileContext)
{
    ListModel& custardModel = ListModel::instance();
    auto worker = new NetWorker();

    std::ifstream infile(fileContext);
    std::string f_str((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
    infile.close();

    rapidjson::Document d;
    d.Parse(f_str.c_str());
    custardModel.reset();

    char index = 0;
    for (const auto &i: Constants::deps_arr) {
        if (d.HasMember(i.c_str()) && d[i.c_str()].IsObject()) {
            for (rapidjson::Value::ConstMemberIterator itr = d[i.c_str()].MemberBegin();
                 itr != d[i.c_str()].MemberEnd(); ++itr) {
                if (itr->value.IsString()) {
                    QString packageName(itr->name.GetString());
                    QString packageVersion(itr->value.GetString());
                    const Constants::RetData rd = Constants::extractSemver(packageVersion.toStdString());
                    custardModel.addData(ListModel::Data {
                        packageName,
                        packageVersion,
                        static_cast<ListModel::DependencyEnum>(index),
                        static_cast<ListModel::StatusEnum>(0),
                        "-",
                        "-",
                        "-",
                        "",
                        rd.flag == Constants::FLAGS::PRAGMA_LTS
                    });
                    if (rd.flag != Constants::FLAGS::PRAGMA_LTS) {
                        //make net_request
                        worker->getPackage(packageName,custardModel.rowCount() - 1, QVariant::fromValue(rd));
                    }
                }
            }
        }
        ++index;
    }
}

Stream::Stream() {}
