#include <gmpxx.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <cstdint>
#include <thread>
#include <mutex>
#include <random>

#include <version.h>
#include <util/gmp.h>

std::mutex mutex_result;

inline void init_bits(mpz_class& a, mpz_class& b, mpz_class& temp, mpz_class& temp2, int start)
{
	mpz_ui_pow_ui(temp2.get_mpz_t(), 2, start);

	mpz_mod(temp.get_mpz_t(), a.get_mpz_t(), temp2.get_mpz_t());

	mpz_div(a.get_mpz_t(), a.get_mpz_t(), temp2.get_mpz_t());
	mpz_mul(b.get_mpz_t(), b.get_mpz_t(), temp2.get_mpz_t());
	
	mpz_add(b.get_mpz_t(), b.get_mpz_t(), temp.get_mpz_t());
}

inline void switch_bits(mpz_class& a, mpz_class& b, mpz_class& temp)
{
	mpz_mod_ui(temp.get_mpz_t(), a.get_mpz_t(), 2);

	mpz_div_ui(a.get_mpz_t(), a.get_mpz_t(), 2);
	mpz_mul_ui(b.get_mpz_t(), b.get_mpz_t(), 2);
	
	mpz_add(b.get_mpz_t(), b.get_mpz_t(), temp.get_mpz_t());
}

inline void rotate_lsb_to_front(mpz_class& x)
{
    if (x == 0)
        return;

    const size_t nbits = mpz_sizeinbase(x.get_mpz_t(), 2);

    const bool lsb = mpz_tstbit(x.get_mpz_t(), 0);

    // Shift right by one bit
    mpz_fdiv_q_2exp(x.get_mpz_t(), x.get_mpz_t(), 1);

    // Put the old LSB at the highest occupied bit position
    if (lsb)
        mpz_setbit(x.get_mpz_t(), nbits - 1);
}

size_t highest_i = 0;

size_t find_factor(const mpz_class& a, const mpz_class& b, int num_threads, int total_work)
{
	auto worker = [&](const mpz_class& a, const mpz_class& b, size_t start, size_t end, size_t& highest_length)
	{
		mpz_class x, y, temp, temp2;

		x = a;
		y = b;
		
		init_bits(x, y, temp, temp2, start);

		for(size_t i = start; i < end; i++)
		{
			switch_bits(x, y, temp);

			mpz_gcd(temp.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
			
			size_t length = mpz_sizeinbase(temp.get_mpz_t(), 2);
			
			if(highest_length < length)
			{
				std::lock_guard<std::mutex> guard(mutex_result);
				
				if(highest_length < length)
				{
					highest_length = length;

					if(highest_i < i)
						highest_i = i;
					
					std::cout << "i = " << i << std::endl;
					std::cout << "length = " << length << std::endl;
					std::cout << "gcd(x, y) = " << temp << std::endl;
					std::cout << "-----------------" << std::endl;
				}
			}
		}

		x = b;
		y = a;
		
		init_bits(x, y, temp, temp2, start);

		for(size_t i = start; i < end; i++)
		{
			switch_bits(x, y, temp);

			mpz_gcd(temp.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
			
			size_t length = mpz_sizeinbase(temp.get_mpz_t(), 2);
			
			if(highest_length < length)
			{
				std::lock_guard<std::mutex> guard(mutex_result);
				
				if(highest_length < length)
				{
					highest_length = length;

					if(highest_i < i)
						highest_i = i;
					
					std::cout << "i = " << i << std::endl;
					std::cout << "length = " << length << std::endl;
					std::cout << "gcd(x, y) = " << temp << std::endl;
					std::cout << "-----------------" << std::endl;
				}
			}
		}
	};

	size_t highest_length = 0;
	
	std::vector<std::thread> threads;
	size_t work_per_thread = total_work / num_threads;

	for (int t = 0; t < num_threads; ++t)
	{
		size_t start = t * work_per_thread;
		size_t end = (t == num_threads - 1) ? total_work : (t + 1) * work_per_thread;
		
		threads.emplace_back(worker, std::ref(a), std::ref(b), start, end, std::ref(highest_length));
	}

	for (auto& t : threads)
	{
		t.join();
	}

	return highest_length;
}

bool generate_random_data(const std::string& file_path, size_t size = 10 * 1024)
{
    std::vector<unsigned char> data(size);

    // High-quality RNG
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 255);

    for (size_t i = 0; i < size; i++)
    {
        data[i] = static_cast<unsigned char>(dist(gen));
    }

    std::ofstream out(file_path, std::ios::binary);
    if (!out)
    {
        return false;
    }

    out.write(reinterpret_cast<const char*>(data.data()), data.size());
    out.close();

    //std::cout << "Generated random file.\n";

	return true;
}

int main(int argc, char* argv[])
{
	mpz_class a, b, div, temp;
	size_t total_data = 64;

	std::vector<int> list(100, 0);

	for(int i = 0; i < 1024; i++)
	{
		generate_random_data("../data/random_data.bin", total_data);

		util::open_file("../data/random_data.bin", a, b);
	
		list[find_factor(a, b, 10, total_data / 2)]++;
	}

	int total = -(8*14);
	
	for(int i = 0; i < list.size(); i++)
	{
		if(list[i] > 0)
		{
			int total_bits_gained = i * list[i];
			int total_extract_q_bits = 5 * list[i];
			int total_map_group_bits = 4 * list[i];
			
			int v = total_bits_gained - total_extract_q_bits - total_map_group_bits;

			total += v;

			std::cout << i << " = " << list[i] << " -> " << v << std::endl;
		}
	}

	std::cout << "highest_i = " << highest_i << std::endl;
	std::cout << "total = " << total << std::endl;
	
	return 0;
}
