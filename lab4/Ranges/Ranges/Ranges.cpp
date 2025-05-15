

#include <iostream>
#include <vector>
#include <ranges>
#include <algorithm>

using namespace std;

int main()
{
	// Zadanie 1 ============================

	cout << "Zadanie 1 ===========================" << endl;
	vector<int> wektor = { 4, 7, 10, 11, 14, 17, 20, 23, 25 };
	
	auto filter = wektor | std::views::filter([](int x) {
		return x > 15;
		});
	for (int x : filter) {
		std::cout << x << " ";
	}
	cout << endl;

	// Zadanie 2 =============================
	cout << "Zadanie 2 =====================" << endl;

	
	std::vector<int> wektor2 = { 18,6,3,12,9,24,27,30,36 };

	auto doAnalizy = wektor2 | std::views::filter([](int x) {
		return x > 10 && x % 3 == 0;
		});

	std::vector<int> posortowane(doAnalizy.begin(), doAnalizy.end());
	std::ranges::sort(posortowane);

	std::cout << "Posortowane liczby: ";
	for (int x : posortowane) {
		std::cout << x << " ";
	}

	auto kwadrat = posortowane | std::views::transform([](int x) {
		return x * x;
		});

	std::cout << "\nKwadraty posortwanych liczb: ";
	for (int x : kwadrat) {
		std::cout << x << " ";
	}
	cout << endl;
	

	//Zadanie 3===================================
	cout << "Zadanie 3 ======================= " << endl;
	std::vector<int> wektor3 = { 2,5,8,11,14,17,20,23,26,27,32,43,50 };

	std::cout << "Widok z liczbami nieparzystymi: ";
	auto nieparzyste = wektor3 | std::views::filter([](int x) {
		return x % 2 != 0;
		});

	for (int x : nieparzyste) {
		std::cout << x << " ";
	}

	std::cout << "\nWidok z przeksztalconymi liczbami: ";
	auto dodaj_jeden = nieparzyste | std::views::transform([](int x) {
		return x + 1;
		});

	for (int x : dodaj_jeden) {
		std::cout << x << " ";
	}

	std::cout << "\nPierwsze 4 liczby z przetworzonego widoku: ";
	auto wyswietl_cztery = dodaj_jeden | std::views::take(4);

	for (int x : wyswietl_cztery) {
		std::cout << x << " ";
	}
	cout << endl;
}

