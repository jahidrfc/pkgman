#include <QString>
#include <regex>
#include <unordered_map>
#ifndef CONSTANTS_H
#define CONSTANTS_H

class Constants
{
public:
    enum FLAGS {
        PRAGMA_LTS,
        FIXED_VER,
        BELOW_SPEC,
        CARET_MAJOR,
        TILDE_MINOR
    };

    struct RetData {
        std::string ver;
        std::string sym;
        FLAGS flag;
        bool has_x;
        bool has_sym;
        std::ptrdiff_t d_len;
    };

    struct SemverData {
        int major;
        int minor;
        int patch;
        std::string pre;
        std::string build;
        bool success;
    };

public:
    static QString baseUrl;
    static std::string acceptHeader;

public:
    static QString getBaseUrl(QString package_name);
    static const char * getAcceptHeader();
    static std::string deps_arr[4];

public:
    static std::regex tag_e;
    static std::regex x_e;
    static std::regex d_e;
    static std::regex sym_e;
    static std::regex r_e;
    static std::unordered_map<std::string, bool> latest_map;
    static std::unordered_map<std::string, FLAGS> action_map;
    static SemverData semver_data;

public:
    static bool IsEqualSemver(const SemverData &smd_a, const SemverData &smd_b);
    static SemverData getSemver(const std::string &s);
    static std::string packSemver(const SemverData &smd);
    static void setSemver(std::string &ver, FLAGS &flag, std::ptrdiff_t d_len, bool has_sym);
    static void setSemantics(RetData &rd);
    static void basic_bump(std::string &ver, FLAGS &flag, FLAGS cmp);
    static void x_replace(std::string &ver, FLAGS &flag, FLAGS &x_flag, bool has_sym, std::ptrdiff_t r_start_pos,
                          std::ptrdiff_t r_end_len,
                          std::ptrdiff_t x_start_pos, std::ptrdiff_t x_end_len);
    static void
    generic_override(std::string &ver, FLAGS &flag, bool has_sym, std::ptrdiff_t r_start_pos, std::ptrdiff_t r_end_len);
    static RetData extractSemver(std::string s);

public:
    static void Init();
public:
    Constants();
};


#endif // CONSTANTS_H
