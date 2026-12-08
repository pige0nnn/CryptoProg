#include <iostream>
#include <string>

#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>

int main(int argc, char* argv[])
{
    using namespace CryptoPP;

    // Проверяем, передано ли имя файла при запуске
    if (argc != 2) {
        std::cerr << "Использование: " << argv[0] << " <имя_файла>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::string digest;

    try {
        SHA256 hash;
        FileSource file(filename.c_str(), true,
            new HashFilter(hash,
                new HexEncoder(
                    new StringSink(digest))));

        // Выводим результат на экран
        std::cout << digest << std::endl;
        
    } catch (const CryptoPP::Exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
