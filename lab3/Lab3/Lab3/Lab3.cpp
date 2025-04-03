#include <fstream>
#include <iostream>
#include <filesystem>
#include <unordered_map>

auto zadanie1() -> void {
    std::filesystem::create_directory("Zadanie1FileSystem");

    std::filesystem::path dir = "Zadanie1FileSystem";
    std::filesystem::path file_path = dir;
    file_path /= "student_info.txt";

    std::ofstream file(file_path);
    if (file) {
        file << "Imię: Maciej\n";
        file << "Nazwisko: Banyś\n";
        file << "Kierunek studiów: Informatyka Ogólnoakademicka\n";
        file << "Rok studiów: 2\n";
        file << "Numer albumu: 311237\n";
        file.close();
    }
    else {
        std::cout << "Nie udało się utworzyć pliku!\n";
        return;
    }

    std::cout << "Pełna ścieszka pliku: " << std::filesystem::absolute(file_path) << '\n';
    std::cout << "Rozszerzenie pliku: " << file_path.extension() << '\n';

    std::filesystem::path new_file_path = dir / "student_data.txt";
    std::filesystem::rename(file_path, new_file_path);

    std::cout << "Nowa nazwa pliku: " << new_file_path.filename() << '\n';
}


auto zadanie2() -> void {
    std::filesystem::path dir = "Zad2";

    if (!std::filesystem::exists(dir)) {
        std::cerr << "Dana scieszka nie istnieje!\n";
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        if (std::filesystem::is_regular_file(entry)) {
            std::ifstream file(entry.path());
            if (file) {
                std::string line;
                while (std::getline(file, line))
                    std::cout << line;
                file.close();
            }
            else
                std::cerr << "Nie udało się otworzyć pliku: " << entry.path() << '\n';
        }
    }
}


auto zadanie3() -> void {
    std::unordered_map<std::string, std::pair<std::size_t, int>> file_sizes;

    std::filesystem::path out_dir = "pk3_new";
    std::filesystem::path in_dir = "C:\\Users\\Maciej\\OneDrive\\Pulpit\\Nowy folder\\21b2484f-gr01-repo";

    std::filesystem::create_directory(out_dir);

    for (const auto& entry : std::filesystem::recursive_directory_iterator(in_dir)) {
        if (std::filesystem::path out{ out_dir / entry.path().filename() };  std::filesystem::is_regular_file(entry) && !std::filesystem::exists(out)) {
            std::string extension = entry.path().extension().string();
            file_sizes[extension].first += std::filesystem::file_size(entry);
            ++file_sizes[extension].second;
            std::filesystem::copy(entry, out);
        }
    }
    int copied_files = 0;
    size_t total_size = 0;
    std::cout << "Rozmiar skopiowanych plikow dla kazdego rozszerzenia:\n";
    for (const auto& [ext, data] : file_sizes) {
        std::cout << ext << " Rozmiar: " << data.first / 1024 << " KB\tSkopiowano " << data.second << " plikow\n";
        copied_files += data.second;
        total_size += data.first;
    }

    std::cout << '\n';
    std::cout << "Calkowity rozmiar skopiowanych plikow: " << total_size / 1024 << " KB\n";
    std::cout << "Ilosc skopiowanych plikow: " << copied_files << '\n';

    std::filesystem::remove_all(in_dir);
}







auto main() -> int 
{
    setlocale(LC_CTYPE, "POLISH");
    /////////////////////////////////
    std::cout << "Zadanie 1:\n";
    zadanie1();
    std::cout << '\n';

    /////////////////////////////////
    std::cout << "Zadanie 2:\n";
    zadanie2();
    std::cout << "\n\n";

    std::cout << "Zadanie 3:\n";
    zadanie3();
    std::cout << '\n';

    return 0;
}



