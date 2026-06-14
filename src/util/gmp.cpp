#include <fstream>
#include <cstdint>

#include <util/gmp.h>

namespace util
{

mpz_class bytes_to_mpz(const std::vector<unsigned char>& data)
{
	mpz_class result;

	// Import raw bytes as a big-endian integer
	mpz_import(result.get_mpz_t(), data.size(), 1, 1, 1, 0, data.data());

	return result;
}

std::vector<unsigned char> mpz_to_bytes(const mpz_class& value)
{
    size_t count = 0;

    void* ptr = mpz_export(nullptr, &count, 1, 1, 1, 0, value.get_mpz_t());

    std::vector<unsigned char> result(count);

    // Second call: actually export
    mpz_export(result.data(), &count, 1, 1, 1, 0, value.get_mpz_t());

    return result;
}

bool open_file(const std::string& file_path, mpz_class& a, mpz_class& b)
{
	std::ifstream file(file_path, std::ios::binary);
	
	if (!file)
	{
		return false;
	}

	std::vector<unsigned char> buffer((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	if (buffer.empty())
	{
		return false;
	}

	size_t half = buffer.size() / 2;

	std::vector<unsigned char> A_data(buffer.begin(), buffer.begin() + half);
	std::vector<unsigned char> B_data(buffer.begin() + half, buffer.end());

	a = bytes_to_mpz(A_data);
	b = bytes_to_mpz(B_data);

	return true;
}

bool write_file(const std::string& file_path, const mpz_class& a, const mpz_class& b)
{
    std::vector<unsigned char> A_out = mpz_to_bytes(a);
    std::vector<unsigned char> B_out = mpz_to_bytes(b);

    uint64_t a_size = A_out.size();
    uint64_t b_size = B_out.size();

    std::ofstream out(file_path, std::ios::binary);

    if (!out)
    {
        return false;
    }

    // write data
    out.write(reinterpret_cast<const char*>(A_out.data()), A_out.size());
    out.write(reinterpret_cast<const char*>(B_out.data()), B_out.size());

	return true;
}

} // namespace util