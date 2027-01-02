//
// Created by kowalski on 2026-12-31.
//

#include "hash_patterns.hpp"
#include <regex>
#include <cctype>
#include <cstddef>

namespace {

bool isAllHex(const std::string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (!std::isxdigit(c)) return false;
    }
    return true;
}

bool isAllUpperHex(const std::string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (!(std::isdigit(c) || (c >= 'A' && c <= 'F'))) return false;
    }
    return true;
}

bool isAllLowerHex(const std::string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (!(std::isdigit(c) || (c >= 'a' && c <= 'f'))) return false;
    }
    return true;
}

bool lenHex(const std::string& s, std::size_t len) {
    return s.size() == len && isAllHex(s);
}

} // namespace

// ============================================================
// Generic
// ============================================================

bool isHexadecimal(const std::string& hash) {
    return isAllHex(hash);
}

// ============================================================
// Message Digest family
// ============================================================

bool isMD2(const std::string& hash) { return lenHex(hash, 32); }
bool isMD4(const std::string& hash) { return lenHex(hash, 32); }
bool isMD5(const std::string& hash) { return lenHex(hash, 32); }

// ============================================================
// SHA-1
// ============================================================

bool isSHA1(const std::string& hash) { return lenHex(hash, 40); }

// ============================================================
// SHA-2 family
// ============================================================

bool isSHA224(const std::string& hash)     { return lenHex(hash, 56);  }
bool isSHA256(const std::string& hash)     { return lenHex(hash, 64);  }
bool isSHA384(const std::string& hash)     { return lenHex(hash, 96);  }
bool isSHA512(const std::string& hash)     { return lenHex(hash, 128); }
bool isSHA512_224(const std::string& hash) { return lenHex(hash, 56);  }
bool isSHA512_256(const std::string& hash) { return lenHex(hash, 64);  }

// ============================================================
// SHA-3 family
// ============================================================

bool isSHA3_224(const std::string& hash) { return lenHex(hash, 56);  }
bool isSHA3_256(const std::string& hash) { return lenHex(hash, 64);  }
bool isSHA3_384(const std::string& hash) { return lenHex(hash, 96);  }
bool isSHA3_512(const std::string& hash) { return lenHex(hash, 128); }

// ============================================================
// Keccak family
// ============================================================

bool isKeccak224(const std::string& hash) { return lenHex(hash, 56);  }
bool isKeccak256(const std::string& hash) { return lenHex(hash, 64);  }
bool isKeccak384(const std::string& hash) { return lenHex(hash, 96);  }
bool isKeccak512(const std::string& hash) { return lenHex(hash, 128); }

// ============================================================
// BLAKE family
// ============================================================

bool isBlake2b512(const std::string& hash) { return lenHex(hash, 128); }
bool isBlake2b256(const std::string& hash) { return lenHex(hash, 64);  }
bool isBlake2s256(const std::string& hash) { return lenHex(hash, 64);  }
bool isBlake2s128(const std::string& hash) { return lenHex(hash, 32);  }
bool isBlake3(const std::string& hash)     { return lenHex(hash, 64);  }

// ============================================================
// RIPEMD family
// ============================================================

bool isRIPEMD128(const std::string& hash) { return lenHex(hash, 32); }
bool isRIPEMD160(const std::string& hash) { return lenHex(hash, 40); }
bool isRIPEMD256(const std::string& hash) { return lenHex(hash, 64); }
bool isRIPEMD320(const std::string& hash) { return lenHex(hash, 80); }

// ============================================================
// Other cryptographic hashes
// ============================================================

bool isWhirlpool(const std::string& hash)   { return lenHex(hash, 128); }
bool isTiger(const std::string& hash)       { return lenHex(hash, 48);  }
bool isTiger2(const std::string& hash)      { return lenHex(hash, 48);  }
bool isGost94(const std::string& hash)      { return lenHex(hash, 64);  }
bool isStreebog256(const std::string& hash) { return lenHex(hash, 64);  }
bool isStreebog512(const std::string& hash) { return lenHex(hash, 128); }
bool isSM3(const std::string& hash)         { return lenHex(hash, 64);  }
bool isHAVAL128(const std::string& hash)    { return lenHex(hash, 32);  }
bool isHAVAL160(const std::string& hash)    { return lenHex(hash, 40);  }
bool isHAVAL192(const std::string& hash)    { return lenHex(hash, 48);  }
bool isHAVAL224(const std::string& hash)    { return lenHex(hash, 56);  }
bool isHAVAL256(const std::string& hash)    { return lenHex(hash, 64);  }

// ============================================================
// Checksums
// ============================================================

bool isCRC16(const std::string& hash)    { return lenHex(hash, 4);  }
bool isCRC32(const std::string& hash)    { return lenHex(hash, 8);  }
bool isCRC64(const std::string& hash)    { return lenHex(hash, 16); }
bool isAdler32(const std::string& hash)  { return lenHex(hash, 8);  }
bool isFNV1_32(const std::string& hash)  { return lenHex(hash, 8);  }
bool isFNV1a_32(const std::string& hash) { return lenHex(hash, 8);  }
bool isFNV1_64(const std::string& hash)  { return lenHex(hash, 16); }
bool isFNV1a_64(const std::string& hash) { return lenHex(hash, 16); }
bool isXXH32(const std::string& hash)    { return lenHex(hash, 8);  }
bool isXXH64(const std::string& hash)    { return lenHex(hash, 16); }

// ============================================================
// Password hashes
// ============================================================

bool isBcrypt(const std::string& hash) {
    static const std::regex re(R"(^\$2[abxy]\$\d{2}\$[./A-Za-z0-9]{53}$)");
    return std::regex_match(hash, re);
}

bool isArgon2(const std::string& hash) {
    static const std::regex re(R"(^\$argon2(id|i|d)\$)");
    return std::regex_search(hash, re);
}
bool isArgon2i(const std::string& hash) {
    static const std::regex re(R"(^\$argon2i\$)");
    return std::regex_search(hash, re);
}
bool isArgon2d(const std::string& hash) {
    static const std::regex re(R"(^\$argon2d\$)");
    return std::regex_search(hash, re);
}
bool isArgon2id(const std::string& hash) {
    static const std::regex re(R"(^\$argon2id\$)");
    return std::regex_search(hash, re);
}

bool isSHA256Crypt(const std::string& hash) {
    static const std::regex re(R"(^\$5\$(rounds=\d+\$)?[./0-9A-Za-z]{1,16}\$[./0-9A-Za-z]{43}$)");
    return std::regex_match(hash, re);
}

bool isSHA512Crypt(const std::string& hash) {
    static const std::regex re(R"(^\$6\$(rounds=\d+\$)?[./0-9A-Za-z]{1,16}\$[./0-9A-Za-z]{86}$)");
    return std::regex_match(hash, re);
}

bool isMD5Crypt(const std::string& hash) {
    static const std::regex re(R"(^\$1\$[./0-9A-Za-z]{1,8}\$[./0-9A-Za-z]{22}$)");
    return std::regex_match(hash, re);
}

bool isPhpassP(const std::string& hash) {
    static const std::regex re(R"(^\$P\$[./0-9A-Za-z]{31}$)");
    return std::regex_match(hash, re);
}
bool isPhpassH(const std::string& hash) {
    static const std::regex re(R"(^\$H\$[./0-9A-Za-z]{31}$)");
    return std::regex_match(hash, re);
}

bool isPBKDF2(const std::string& hash) {
    static const std::regex re(R"(^pbkdf2_(sha1|sha224|sha256|sha384|sha512)\$\d+\$[A-Za-z0-9+/=]+\$[A-Za-z0-9+/=]+$)");
    return std::regex_match(hash, re);
}

// ============================================================
// LDAP
// ============================================================

bool isLdapSHA(const std::string& hash) {
    static const std::regex re(R"(^\{SHA\}[A-Za-z0-9+/]{27}=$)");
    return std::regex_match(hash, re);
}
bool isLdapSSHA(const std::string& hash) {
    static const std::regex re(R"(^\{SSHA\}[A-Za-z0-9+/]{27,}={0,2}$)");
    return std::regex_match(hash, re);
}
bool isLdapMD5(const std::string& hash) {
    static const std::regex re(R"(^\{MD5\}[A-Za-z0-9+/]{22}==$)");
    return std::regex_match(hash, re);
}
bool isLdapSMD5(const std::string& hash) {
    static const std::regex re(R"(^\{SMD5\}[A-Za-z0-9+/]{22,}={0,2}$)");
    return std::regex_match(hash, re);
}

// ============================================================
// Application-specific
// ============================================================

bool isDjangoPBKDF2(const std::string& hash) {
    static const std::regex re(R"(^pbkdf2_(sha1|sha256|sha512)\$\d+\$[A-Za-z0-9+/]+\$[A-Za-z0-9+/]+$)");
    return std::regex_match(hash, re);
}

bool isJoomla(const std::string& hash) {
    static const std::regex re(R"(^[0-9a-f]{32}:[A-Za-z0-9]{16,}$)");
    return std::regex_match(hash, re);
}

bool isMySQL4(const std::string& hash) {
    static const std::regex re(R"(^\*[0-9A-F]{40}$)");
    return std::regex_match(hash, re);
}

bool isMySQL323(const std::string& hash) {
    return hash.size() == 16 && isAllLowerHex(hash);
}

bool isPostgres(const std::string& hash) {
    static const std::regex re(R"(^md5[0-9a-f]{32}$)");
    return std::regex_match(hash, re);
}

bool isOracle10g(const std::string& hash) {
    return hash.size() == 16 && isAllUpperHex(hash);
}
bool isOracle11g(const std::string& hash) {
    return hash.size() == 16 && isAllUpperHex(hash);
}

bool isMSSQL2000(const std::string& hash) {
    static const std::regex re(R"(^0x0100[0-9a-fA-F]{48}$)");
    return std::regex_match(hash, re);
}
bool isMSSQL2012(const std::string& hash) {
    static const std::regex re(R"(^0x0200[0-9a-fA-F]{72}$)");
    return std::regex_match(hash, re);
}

bool isNTLM(const std::string& hash) {
    return lenHex(hash, 32);
}
bool isLM(const std::string& hash) {
    return hash.size() == 32 && isAllUpperHex(hash);
}

bool isBase64MD5(const std::string& hash) {
    static const std::regex re(R"(^[A-Za-z0-9+/]{22}==$)");
    return std::regex_match(hash, re);
}
bool isBase64SHA1(const std::string& hash) {
    static const std::regex re(R"(^[A-Za-z0-9+/]{27}=$)");
    return std::regex_match(hash, re);
}
bool isBase64SHA256(const std::string& hash) {
    static const std::regex re(R"(^[A-Za-z0-9+/]{43}=$)");
    return std::regex_match(hash, re);
}