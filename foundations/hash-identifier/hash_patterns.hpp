//
// Created by kowalski on 2026-12-31.
//

#ifndef KRYPTONSECCPP_HASH_PATTERNS_HPP
#define KRYPTONSECCPP_HASH_PATTERNS_HPP
#include <string>

// ---- Generic ----
bool isHexadecimal(const std::string& hash);

// ---- Message Digest family ----
bool isMD2(const std::string& hash);
bool isMD4(const std::string& hash);
bool isMD5(const std::string& hash);

// ---- SHA-1 ----
bool isSHA1(const std::string& hash);

// ---- SHA-2 family ----
bool isSHA224(const std::string& hash);
bool isSHA256(const std::string& hash);
bool isSHA384(const std::string& hash);
bool isSHA512(const std::string& hash);
bool isSHA512_224(const std::string& hash);
bool isSHA512_256(const std::string& hash);

// ---- SHA-3 family ----
bool isSHA3_224(const std::string& hash);
bool isSHA3_256(const std::string& hash);
bool isSHA3_384(const std::string& hash);
bool isSHA3_512(const std::string& hash);

// ---- Keccak family ----
bool isKeccak224(const std::string& hash);
bool isKeccak256(const std::string& hash);
bool isKeccak384(const std::string& hash);
bool isKeccak512(const std::string& hash);

// ---- BLAKE family ----
bool isBlake2b512(const std::string& hash);
bool isBlake2b256(const std::string& hash);
bool isBlake2s256(const std::string& hash);
bool isBlake2s128(const std::string& hash);
bool isBlake3(const std::string& hash);

// ---- RIPEMD family ----
bool isRIPEMD128(const std::string& hash);
bool isRIPEMD160(const std::string& hash);
bool isRIPEMD256(const std::string& hash);
bool isRIPEMD320(const std::string& hash);

// ---- Other cryptographic hashes ----
bool isWhirlpool(const std::string& hash);
bool isTiger(const std::string& hash);
bool isTiger2(const std::string& hash);
bool isGost94(const std::string& hash);
bool isStreebog256(const std::string& hash);
bool isStreebog512(const std::string& hash);
bool isSM3(const std::string& hash);
bool isHAVAL128(const std::string& hash);
bool isHAVAL160(const std::string& hash);
bool isHAVAL192(const std::string& hash);
bool isHAVAL224(const std::string& hash);
bool isHAVAL256(const std::string& hash);

// ---- Checksums ----
bool isCRC16(const std::string& hash);
bool isCRC32(const std::string& hash);
bool isCRC64(const std::string& hash);
bool isAdler32(const std::string& hash);
bool isFNV1_32(const std::string& hash);
bool isFNV1a_32(const std::string& hash);
bool isFNV1_64(const std::string& hash);
bool isFNV1a_64(const std::string& hash);
bool isXXH32(const std::string& hash);
bool isXXH64(const std::string& hash);

// ---- Password hashes ----
bool isBcrypt(const std::string& hash);
bool isArgon2(const std::string& hash);
bool isArgon2i(const std::string& hash);
bool isArgon2d(const std::string& hash);
bool isArgon2id(const std::string& hash);
bool isSHA256Crypt(const std::string& hash);   // $5$
bool isSHA512Crypt(const std::string& hash);   // $6$
bool isMD5Crypt(const std::string& hash);      // $1$
bool isPhpassP(const std::string& hash);       // $P$
bool isPhpassH(const std::string& hash);       // $H$
bool isPBKDF2(const std::string& hash);

// ---- LDAP ----
bool isLdapSHA(const std::string& hash);
bool isLdapSSHA(const std::string& hash);
bool isLdapMD5(const std::string& hash);
bool isLdapSMD5(const std::string& hash);

// ---- Application-specific ----
bool isDjangoPBKDF2(const std::string& hash);
bool isJoomla(const std::string& hash);
bool isMySQL4(const std::string& hash);
bool isMySQL323(const std::string& hash);
bool isPostgres(const std::string& hash);
bool isOracle10g(const std::string& hash);
bool isOracle11g(const std::string& hash);
bool isMSSQL2000(const std::string& hash);
bool isMSSQL2012(const std::string& hash);
bool isNTLM(const std::string& hash);
bool isLM(const std::string& hash);
bool isBase64MD5(const std::string& hash);
bool isBase64SHA1(const std::string& hash);
bool isBase64SHA256(const std::string& hash);

#endif // KRYPTONSECCPP_HASH_PATTERNS_HPP