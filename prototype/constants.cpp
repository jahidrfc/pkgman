#include "constants.h"

QString Constants::getBaseUrl(QString package_name) {
    return baseUrl + package_name;
}

const char *Constants::getAcceptHeader() {
    return acceptHeader.c_str();
}

bool Constants::IsEqualSemver(const SemverData &smd_a, const SemverData &smd_b)
{
    return (smd_a.major == smd_b.major) && (smd_a.minor == smd_b.minor) && (smd_a.patch == smd_b.patch);
}

Constants::SemverData Constants::getSemver(const std::string &s) {
    std::smatch match;

    if (std::regex_search(s, match, r_e) && match.size() > 1) {
        semver_data = {
            std::stoi(match.str(1)),
            std::stoi(match.str(2)),
            std::stoi(match.str(3)),
            std::string(match.str(4)),
            std::string(match.str(5)),
            true
        };
    }

    return semver_data;
}

std::string Constants::packSemver(const SemverData &smd) {
    return std::string(std::to_string(smd.major) + "." + std::to_string(smd.minor) + "." + std::to_string(smd.patch) +
                       (!smd.pre.empty() ? "-" + std::string(smd.pre) : "") +
                       (!smd.build.empty() ? "+" + std::string(smd.build) : ""));
}

void Constants::setSemver(std::string &ver, FLAGS &flag, std::ptrdiff_t d_len, bool has_sym) {
    switch (d_len) {
    case 0: {
        ver += ".0.0";
        flag = has_sym ? (flag == FLAGS::FIXED_VER || flag == FLAGS::TILDE_MINOR ? FLAGS::CARET_MAJOR : flag)
                       : FLAGS::CARET_MAJOR;
        break;
    }
    case 1: {
        ver += ".0";
        flag = has_sym && (flag == FLAGS::CARET_MAJOR || flag == FLAGS::TILDE_MINOR) ? FLAGS::FIXED_VER : flag;
        break;
    }
    default: {
        flag = has_sym && (flag == FLAGS::CARET_MAJOR || flag == FLAGS::TILDE_MINOR) ? FLAGS::FIXED_VER : flag;
        break;
    }
    }
}

void Constants::setSemantics(RetData &rd) {
    SemverData smd = getSemver(rd.ver);
    rd.ver = rd.has_sym ? (rd.sym != "<" ? rd.sym : "<=") : "";
    if (rd.has_x) {
        if (rd.d_len == 1) {
            rd.ver += std::to_string(smd.major) + ".x";
        } else {
            rd.ver += std::to_string(smd.major) + "." + std::to_string(smd.minor) + ".x";
        }
    } else {
        if (rd.d_len == 0) {
            rd.ver += std::to_string(smd.major);
        } else if (rd.d_len == 1) {
            rd.ver += std::to_string(smd.major) + "." + std::to_string(smd.minor);
        } else {
            rd.ver += std::to_string(smd.major) + "." + std::to_string(smd.minor) + "." +
                      std::to_string(smd.patch);
        }
    }
}

void Constants::basic_bump(std::string &ver, FLAGS &flag, FLAGS cmp) {
    SemverData smd = getSemver(ver);
    if (smd.success) {
        switch (cmp) {
        case FLAGS::TILDE_MINOR: {
            smd.minor += 1;
            smd.patch = 0;
            break;
        }
        case FLAGS::CARET_MAJOR: {
            smd.major += 1;
            smd.minor = 0;
            smd.patch = 0;
            break;
        }
        default: {
            break;
        }
        }
        ver = packSemver(smd);
        flag = FLAGS::BELOW_SPEC;
    } else {
        flag = FLAGS::PRAGMA_LTS;
    }
}

void Constants::x_replace(std::string &ver, FLAGS &flag, FLAGS &x_flag, bool has_sym, std::ptrdiff_t r_start_pos, std::ptrdiff_t r_end_len, std::ptrdiff_t x_start_pos, std::ptrdiff_t x_end_len) {
    ver.replace(x_start_pos, x_end_len, x_flag == FLAGS::CARET_MAJOR ? ".0.0" : ".0");
    if (has_sym) {
        ver.replace(r_start_pos, r_end_len, "");
    }
    switch (flag) {
    case FLAGS::TILDE_MINOR:
    case FLAGS::FIXED_VER: {
        basic_bump(ver, flag, x_flag);
        break;
    }
    case CARET_MAJOR: {
        basic_bump(ver, flag, FLAGS::CARET_MAJOR);
        break;
    }
    default: {
        break;
    }
    }
}

void Constants::generic_override(std::string &ver, FLAGS &flag, bool has_sym, std::ptrdiff_t r_start_pos, std::ptrdiff_t r_end_len) {
    if (has_sym) {
        ver.replace(r_start_pos, r_end_len, "");
    }
    switch (flag) {
    case FLAGS::CARET_MAJOR:
    case FLAGS::TILDE_MINOR: {
        basic_bump(ver, flag, flag);
        break;
    }
    default: {
        break;
    }
    }
}

Constants::RetData Constants::extractSemver(std::string s) {
    std::smatch match_x, match_sym;
    bool has_x = false, has_sym = false;
    FLAGS x_flag, g_flag = FLAGS::PRAGMA_LTS;
    std::string g_tag, g_sym;
    std::ptrdiff_t d_len, x_start_pos, x_end_len, r_start_pos, r_end_len;

    for (std::sregex_iterator i = std::sregex_iterator(s.begin(), s.end(), tag_e); i != std::sregex_iterator(); ++i) {
        const std::smatch &match_tag = *i;
        g_tag = match_tag.str();
    }

    if (!g_tag.empty() && !latest_map[g_tag]) {
        d_len = std::distance(std::sregex_iterator(g_tag.begin(), g_tag.end(), d_e),
                              std::sregex_iterator());

        if (std::regex_search(g_tag, match_x, x_e) && !match_x.empty()) {
            x_start_pos = match_x.position();
            x_end_len = match_x.length();
            has_x = true;
            x_flag = d_len == 1 ? FLAGS::CARET_MAJOR : FLAGS::TILDE_MINOR;
        }

        if (std::regex_search(g_tag, match_sym, sym_e) && !match_sym.empty()) {
            r_start_pos = match_sym.position();
            r_end_len = match_sym.length();
            g_sym = match_sym.str();
            g_flag = action_map[g_sym];
            has_sym = true;
        } else {
            g_flag = action_map[""];
        }

        if (has_x) {
            x_replace(g_tag, g_flag, x_flag, has_sym, r_start_pos, r_end_len,
                      x_start_pos, x_end_len);
        } else {
            setSemver(g_tag, g_flag, d_len, has_sym);
            generic_override(g_tag, g_flag, has_sym, r_start_pos, r_end_len);
        }
    }

    return RetData{
        g_tag,
        g_sym,
        g_flag,
        has_x,
        has_sym,
        d_len
    };
}

void Constants::Init() {
    baseUrl = "https://registry.npmjs.org/";
    acceptHeader = "application/vnd.npm.install-v1+json";
    tag_e = R"(\S+)";
    x_e = R"(\.x)";
    d_e = R"(\.)";
    sym_e = R"(>=|<=|[~^=><])"; r_e =
        R"(^(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(?:-((?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(?:\.(?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(?:\+([0-9a-zA-Z-]+(?:\.[0-9a-zA-Z-]+)*))?$)";

    deps_arr[0] ="dependencies";
    deps_arr[1] = "devDependencies";
    deps_arr[2] =  "peerDependencies";
    deps_arr[3] = "optionalDependencies";

    latest_map = {
        {"",       true},
        {"*",      true},
        {"x",      true},
        {"=x",     true},
        {">x",     true},
        {">=x",    true},
        {"<x",     true},
        {"<=x",    true},
        {"latest", true}
    };
    action_map = {
        {"",   FLAGS::FIXED_VER},
        {"=",  FLAGS::FIXED_VER},
        {"^",  FLAGS::CARET_MAJOR},
        {"~",  FLAGS::TILDE_MINOR},
        {">",  FLAGS::PRAGMA_LTS},
        {">=", FLAGS::PRAGMA_LTS},
        {"<",  FLAGS::BELOW_SPEC},
        {"<=", FLAGS::FIXED_VER}
    };
    semver_data = {
        0,
        0,
        0,
        "",
        "",
        false
    };
}

Constants::Constants() {}
QString Constants::baseUrl;
std::string Constants::acceptHeader;
std::string Constants::deps_arr[4];
std::regex Constants::tag_e;
std::regex Constants::x_e;
std::regex Constants::d_e;
std::regex Constants::sym_e;
std::regex Constants::r_e;
std::unordered_map<std::string, bool> Constants::latest_map;
std::unordered_map<std::string, Constants::FLAGS> Constants::action_map;
Constants::SemverData Constants::semver_data;
