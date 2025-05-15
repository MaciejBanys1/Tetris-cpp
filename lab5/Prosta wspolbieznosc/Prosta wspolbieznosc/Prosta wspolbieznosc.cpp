#include <iostream>
#include <future>
#include <stdexcept>
#include <vector>
#include <thread>

using namespace std;



double dodawanie(double a, double b) {
	return a + b;
}

double mnozenie(double a, double b) {
	return a * b;
}

double dzielenie(double a, double b) {
	if (b == 0) {
		throw std::runtime_error("Dzielenie przez zero!");
	}
	return a / b;
}


long long sumaKwadratow(int start, int end) {
	long long suma = 0;
	for (int i = start; i <= end; ++i) {
		suma += static_cast<long long>(i) * i;
	}
	return suma;
}
int main()
{
   //Zadanie 1=========================================

	cout << "================== Zadanie 1 ===================" << endl;
	


	double a = 5;
	double b = 8;

	
	auto sumaFuture = std::async(std::launch::async, dodawanie, a, b);

	 
	std::packaged_task<double(double, double)> taskMultiply(mnozenie);
	std::future<double> mulFuture = taskMultiply.get_future();
	a = 4;
	b = 5;
	taskMultiply(a, b);


	std::cout << "Wynik z dodawania: " << sumaFuture.get() << "\n";
	std::cout << "Wynik z mnozenia: " << mulFuture.get() << "\n";

	// Zadanie 2=============================================
	cout << "====================== Zadanie 2 =================" << endl;


	std::promise<double> divPromise;
	std::future<double> divFuture = divPromise.get_future();

	a = 16;
	b = 4;

	std::async(std::launch::async, [&divPromise, &a, &b]() {
		try { divPromise.set_value(dzielenie(a, b)); }
		catch (...) { divPromise.set_exception(std::current_exception()); } 
		});

	try {
		std::cout << "Wynik z dzielenia: " << divFuture.get() << "\n";
	}
	catch (const std::exception& ex) {
		std::cout << "Blad przy dzieleniu: " << ex.what() << "\n";
	}

	// Zadanie 3 ============================================
	cout << "====================== Zadanie 3 =====================" << endl;

	static unsigned int THREADS = std::thread::hardware_concurrency();
	constexpr int rozmiar = 10;

	std::vector<std::future<long long>> futures;
	int block_size = rozmiar / THREADS;

	for (int i = 0; i < THREADS; ++i) {
		int begin = i * block_size;
		int end = (i == THREADS - 1) ? rozmiar : (i + 1) * block_size; 

		futures.emplace_back(std::async(std::launch::async, sumaKwadratow, begin, end));
	}

	long long multi_suma = 0;
	for (auto& future : futures) {
		multi_suma += future.get();
	}

	std::cout << "Suma: " << multi_suma << "\n";
}

