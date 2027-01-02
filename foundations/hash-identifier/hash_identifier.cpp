//
// Created by kowalski on 2026-12-31.
//

#include <vector>
#include "hash_patterns.hpp"
#include "hash_identifier.hpp"

namespace {
struct Entry {
    bool (*fn)(const std::string&);
    const char* name;
    const char* desc;
};

// Toutes les entrées sont testées; les correspondances ambiguës
// (même longueur) sont toutes ajoutées au résultat.
const Entry kEntries[] = {
    // --- Checksums (courts) ---
    { isCRC16,        "CRC-16",        "Cyclic Redundancy Check 16-bit" },
    { isCRC32,        "CRC-32",        "Cyclic Redundancy Check 32-bit" },
    { isAdler32,      "Adler-32",      "Adler-32 checksum" },
    { isFNV1_32,      "FNV-1 (32)",    "Fowler-Noll-Vo hash, 32-bit" },
    { isFNV1a_32,     "FNV-1a (32)",   "Fowler-Noll-Vo hash, 32-bit (variant a)" },
    { isXXH32,        "xxHash32",      "xxHash 32-bit" },
    { isCRC64,        "CRC-64",        "Cyclic Redundancy Check 64-bit" },
    { isFNV1_64,      "FNV-1 (64)",    "Fowler-Noll-Vo hash, 64-bit" },
    { isFNV1a_64,     "FNV-1a (64)",   "Fowler-Noll-Vo hash, 64-bit (variant a)" },
    { isXXH64,        "xxHash64",      "xxHash 64-bit" },
    { isMySQL323,     "MySQL 3.23",    "MySQL 3.23 password hash (16 lowercase hex)" },
    { isOracle10g,    "Oracle 10g",    "Oracle 10g password hash (16 uppercase hex)" },
    { isOracle11g,    "Oracle 11g",    "Oracle 11g password hash (16 uppercase hex)" },

    // --- 128-bit (32 hex) ---
    { isMD2,          "MD2",           "Message Digest Algorithm 2" },
    { isMD4,          "MD4",           "Message Digest Algorithm 4" },
    { isMD5,          "MD5",           "Message Digest Algorithm 5" },
    { isNTLM,         "NTLM",          "Windows NTLM password hash" },
    { isLM,           "LM",            "Windows LAN Manager hash" },
    { isRIPEMD128,    "RIPEMD-128",    "RIPEMD 128-bit" },
    { isHAVAL128,     "HAVAL-128",     "HAVAL 128-bit" },
    { isBlake2s128,   "BLAKE2s-128",   "BLAKE2s with 128-bit output" },
    { isJoomla,       "Joomla",        "Joomla! password hash (md5:salt)" },

    // --- 160-bit (40 hex) ---
    { isSHA1,         "SHA-1",         "Secure Hash Algorithm 1" },
    { isRIPEMD160,    "RIPEMD-160",    "RIPEMD 160-bit" },
    { isHAVAL160,     "HAVAL-160",     "HAVAL 160-bit" },

    // --- 192-bit (48 hex) ---
    { isTiger,        "Tiger",         "Tiger hash (192-bit)" },
    { isTiger2,       "Tiger2",        "Tiger2 hash (192-bit)" },
    { isHAVAL192,     "HAVAL-192",     "HAVAL 192-bit" },

    // --- 224-bit (56 hex) ---
    { isSHA224,       "SHA-224",       "Secure Hash Algorithm 224" },
    { isSHA512_224,   "SHA-512/224",   "SHA-512 truncated to 224 bits" },
    { isSHA3_224,     "SHA3-224",      "SHA-3 224-bit" },
    { isKeccak224,    "Keccak-224",    "Keccak 224-bit" },
    { isHAVAL224,     "HAVAL-224",     "HAVAL 224-bit" },

    // --- 256-bit (64 hex) ---
    { isSHA256,       "SHA-256",       "Secure Hash Algorithm 256" },
    { isSHA512_256,   "SHA-512/256",   "SHA-512 truncated to 256 bits" },
    { isSHA3_256,     "SHA3-256",      "SHA-3 256-bit" },
    { isKeccak256,    "Keccak-256",    "Keccak 256-bit" },
    { isBlake2b256,   "BLAKE2b-256",   "BLAKE2b with 256-bit output" },
    { isBlake2s256,   "BLAKE2s-256",   "BLAKE2s with 256-bit output" },
    { isBlake3,       "BLAKE3",        "BLAKE3 (256-bit)" },
    { isRIPEMD256,    "RIPEMD-256",    "RIPEMD 256-bit" },
    { isGost94,       "GOST R 34.11-94","GOST R 34.11-94 hash" },
    { isStreebog256,  "Streebog-256",  "GOST R 34.11-2012 (256-bit)" },
    { isSM3,          "SM3",           "Chinese SM3 hash (256-bit)" },
    { isHAVAL256,     "HAVAL-256",     "HAVAL 256-bit" },

    // --- 320-bit (80 hex) ---
    { isRIPEMD320,    "RIPEMD-320",    "RIPEMD 320-bit" },

    // --- 384-bit (96 hex) ---
    { isSHA384,       "SHA-384",       "Secure Hash Algorithm 384" },
    { isSHA3_384,     "SHA3-384",      "SHA-3 384-bit" },
    { isKeccak384,    "Keccak-384",    "Keccak 384-bit" },

    // --- 512-bit (128 hex) ---
    { isSHA512,       "SHA-512",       "Secure Hash Algorithm 512" },
    { isSHA3_512,     "SHA3-512",      "SHA-3 512-bit" },
    { isKeccak512,    "Keccak-512",    "Keccak 512-bit" },
    { isBlake2b512,   "BLAKE2b-512",   "BLAKE2b with 512-bit output" },
    { isWhirlpool,    "Whirlpool",     "Whirlpool hash (512-bit)" },
    { isStreebog512,  "Streebog-512",  "GOST R 34.11-2012 (512-bit)" },

    // --- Password hashes (format-based) ---
    { isBcrypt,       "Bcrypt",        "Bcrypt password hashing function" },
    { isArgon2id,     "Argon2id",      "Argon2id password hashing" },
    { isArgon2i,      "Argon2i",       "Argon2i password hashing" },
    { isArgon2d,      "Argon2d",       "Argon2d password hashing" },
    { isArgon2,       "Argon2",        "Argon2 password hashing (generic)" },
    { isSHA256Crypt,  "SHA-256 crypt", "SHA-256 crypt(3) password hash ($5$)" },
    { isSHA512Crypt,  "SHA-512 crypt", "SHA-512 crypt(3) password hash ($6$)" },
    { isMD5Crypt,     "MD5 crypt",     "MD5 crypt(3) password hash ($1$)" },
    { isPhpassP,      "phpass ($P$)",  "phpass portable hash ($P$)" },
    { isPhpassH,      "phpass ($H$)",  "phpass hash ($H$)" },
    { isPBKDF2,       "PBKDF2",        "PBKDF2 password hash" },
    { isDjangoPBKDF2, "Django PBKDF2", "Django default password hash" },

    // --- LDAP ---
    { isLdapSHA,      "LDAP {SHA}",    "LDAP {SHA} (Base64 SHA-1)" },
    { isLdapSSHA,     "LDAP {SSHA}",   "LDAP {SSHA} (salted SHA-1)" },
    { isLdapMD5,      "LDAP {MD5}",    "LDAP {MD5} (Base64 MD5)" },
    { isLdapSMD5,     "LDAP {SMD5}",   "LDAP {SMD5} (salted MD5)" },

    // --- Databases ---
    { isMySQL4,       "MySQL 4.1+",    "MySQL native password hash (*SHA1)" },
    { isPostgres,     "PostgreSQL",    "PostgreSQL md5 password hash" },
    { isMSSQL2000,    "MSSQL 2000/05", "Microsoft SQL Server 2000/2005 password hash" },
    { isMSSQL2012,    "MSSQL 2012",    "Microsoft SQL Server 2012 password hash" },

    // --- Base64-encoded ---
    { isBase64MD5,    "Base64(MD5)",   "Base64-encoded MD5" },
    { isBase64SHA1,   "Base64(SHA-1)", "Base64-encoded SHA-1" },
    { isBase64SHA256, "Base64(SHA-256)","Base64-encoded SHA-256" },
};

} // namespace

std::vector<HashResult> identifyHash(const std::string& hash) {
    std::vector<HashResult> results;

    for (const auto& e : kEntries) {
        if (e.fn(hash)) {
            results.push_back({ e.name, e.desc });
        }
    }

    return results;
}