#include <regex>
#include <string>
#include <iostream>

using namespace std;

int main()
{



	cout << "Zadanie 1 ================================" << endl;
	string NapisZad1 = "ala ma kota";

	regex test1Zad1("kota");
	if (regex_search(NapisZad1, test1Zad1)) {
		cout << "Slowo kota znajduje sie w napisie" << endl;
	}

	regex test2Zad1("Kota");
	if (regex_search(NapisZad1, test2Zad1)) {
		cout << "Slowo Kota znajduje sie w napisie" << endl;
	}

	cout << "Zadanie 2 =================================" << endl;

	string NapisZad2 = "aLa MA KOtA i CHomIka";

	regex test1Zad2("[Kk][Oo][Tt][Aa]");

	NapisZad2 = regex_replace(NapisZad2, test1Zad2, "psa");
	cout << NapisZad2 << endl;



	cout << "Zadanie 3 ==================================" << endl;

	string Napis1Zad3 = "aLa Ma kOtA";
	string Napis2Zad3 = "aLa_MA_pSA_123";


	regex test1Zad3("[Kk][Oo][Tt][Aa]|[Pp][Ss][Aa]");



	if (regex_search(Napis1Zad3, test1Zad3)) {
		cout << "Tekst zawiera slowo kota" << endl;
	}

	if (regex_search(Napis2Zad3, test1Zad3)) {
		cout << "Tekst zawiera slowo psa" << endl;
	}


	regex test2Zad3("\\s");
	if (regex_search(Napis1Zad3, test2Zad3)) {
		cout << "Tekst zawiera biale znaki" << endl;
	}

	if (regex_search(Napis2Zad3, test2Zad3)) {
		cout << "Tekst zawiera biale znaki" << endl;
	}


	regex test3Zad3("\\d");
	if (regex_search(Napis1Zad3, test3Zad3)) {
		cout << "Tekst zawiera cyfry" << endl;
	}

	if (regex_search(Napis2Zad3, test3Zad3)) {
		cout << "Tekst zawiera cyfry" << endl;
	}







	cout << "Zadanie 4===============================" << endl;

	string Napis1Zad4 = "ala ma kota";

	regex test1Zad4(".{5}.*");
	regex test2Zad4(".{15}.*");
	regex test3Zad4("^a");
	regex test4Zad4("k$");

	if (regex_search(Napis1Zad4, test1Zad4)) {
		cout << "tekst ma conajmniej 5 znaków" << endl;
	}

	if (regex_search(Napis1Zad4, test2Zad4)) {
		cout << "tekst ma conajmniej 5 znaków" << endl;
	}

	if (regex_search(Napis1Zad4, test3Zad4)) {
		cout << "tekst zaczyna sie na a" << endl;
	}
	if (regex_search(Napis1Zad4, test4Zad4)) {
		cout << "tekst konczy sie na k" << endl;
	}
	

	cout << "Zadanie 5====================" << endl;

	string Napis1Zad5 = "aLa MA KOtA";
	string Napis2Zad5 = "kOtA MA aLa";

	regex test1Zad5("[Kk][Oo][Tt][Aa]$");
	regex test2Zad5("^[a]|[a]$");


	if (regex_search(Napis1Zad5, test1Zad5)) {
		cout << "tekst konczy sie na kota" << endl;
	}
	if (regex_search(Napis2Zad5, test1Zad5)) {
		cout << "tekst konczy sie na kota" << endl;
	}

	if (regex_search(Napis1Zad5, test2Zad5)) {
		cout << "tekst konczy sie lub zaczyna na a" << endl;
	}
	if (regex_search(Napis1Zad5, test2Zad5)) {
		cout << "tekst konczy sie lub zaczyna na a" << endl;
	}


}

