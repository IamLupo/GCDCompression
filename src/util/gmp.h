#ifndef UTIL_GMP_H
#define UTIL_GMP_H

#include <gmpxx.h>
#include <vector>

namespace util
{
	mpz_class bytes_to_mpz(const std::vector<unsigned char>& data);
	std::vector<unsigned char> mpz_to_bytes(const mpz_class& value);
	
	bool open_file(const std::string& file_path, mpz_class& a, mpz_class& b);
	bool write_file(const std::string& file_path, const mpz_class& a, const mpz_class& b);

} // namespace util

#endif // UTIL_GMP_H