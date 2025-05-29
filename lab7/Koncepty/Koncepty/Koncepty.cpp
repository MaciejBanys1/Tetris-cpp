
#include <iostream>
#include <vector>
#include <concepts>

using namespace std;

template <typename T>
    requires (std::integral<T> || std::floating_point<T>)

double odwrotnosc(T x) {
    return 1.0 / x;
}

//====================================


template <typename T, typename U>
    requires (same_as<T,U>)
bool are_equal(T a, U b) {
    return a == b;
}
//============================

template <typename T>
concept Iterowalny = requires(T t) {
    { t.begin() } -> std::input_iterator;
    { t.end() } -> std::input_iterator;
};
//======================================

template <Iterowalny T>
void wypisz_pierwszy(const T& c) {
    std::cout << *c.begin() << "\n";
}
//======================================
template<typename T>
concept Sendable = requires(T t) {
    { t.send() } -> std::same_as<void>;
};

class Email {
public:
    void send() {
        std::cout << "Przesylanie maila" << endl;
    }
};

class Message {
public:
    void send() {
        std::cout << "Przesylanie wiadomosci" << endl;
    }
};

class Notes {
public:
    void save() {
        std::cout << "zapisane" << endl;
    }
};

template<Sendable T>
void process(T notif) {
    notif.send();
}

    

int main()
{
    cout << "========================= Zadanie 1 =============================" << endl;
    cout << odwrotnosc(2.0) << endl;
    cout << odwrotnosc(2.5) << endl;

    cout << "=========================== Zadanie 2 ============================ " << endl;

    cout << are_equal(5, 5) << endl;
    cout << are_equal(5.5, 2.5) << endl;
     
    cout << "========================== Zadanie 3 ============================" << endl;
    vector<int> v = { 10, 20, 30 };
    int k = 1;
    wypisz_pierwszy(v);

    cout << "========================== Zadanie 4 =============================" << endl;
 
    Email email;
    Message message;
    Notes note;

    process(email);
    process(message);

}

