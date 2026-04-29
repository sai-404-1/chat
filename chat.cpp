#include <iterator>
#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>
#include <string>
#include <functional>

// this code from stackoverflow, not my
std::string get_last_line(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file)
        return "";

    file.seekg(0, std::ios::end);
    std::streamoff pos = file.tellg();

    std::string line;
    bool found_text = false;

    while (pos-- > 0)
    {
        file.seekg(pos);

        char ch;
        file.get(ch);

        if (ch == '\n' || ch == '\r')
        {
            if (found_text)
                break;

            continue;
        }

        found_text = true;
        line.insert(line.begin(), ch);
    }

    return line;
}

void check_chat(
    const std::string FILE_CHAT_NAME, std::string &last_line, std::string sender, char USER_SYMBOL)
{
    while (1)
    {
        std::string possible_last_line{get_last_line(FILE_CHAT_NAME)};
        if (possible_last_line.find(sender) == std::string::npos)
        {    if (last_line != possible_last_line)
            {
                last_line = possible_last_line;
                std::cout << "\n";
                std::cout << possible_last_line << "\n";
                std::cout << USER_SYMBOL << " ";
            };
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void user_input(std::string FILE_CHAT_NAME, char USER_SYMBOL, std::string sender)
{
    while (1)
    {
        std::string message_of_text{""};
        std::cout << USER_SYMBOL << " ";
        std::getline(std::cin, message_of_text);
        if (message_of_text == ""){}
        else
        {
            std::ofstream outFile(FILE_CHAT_NAME, std::ios::app);
            if (outFile.is_open())
            {
                outFile << sender << " " << USER_SYMBOL << " " << message_of_text << std::endl;
                outFile.close();
            }
        }
    }
}

int main()
{
    const std::string FILE_CHAT_NAME{"f.txt"};
    const char USER_SYMBOL{'>'};
    std::string last_line{""};

    system("clear");
    std::cout << ("BLACK ATLANTICS CHAT v1.0") << std::endl;
    std::cout << ("Enter your name: ");
    system("clear");

    std::string sender;
    std::cin >> sender;

    std::thread checking(
        check_chat,
        FILE_CHAT_NAME,
        std::ref(last_line),
        sender,
        USER_SYMBOL);

    std::ifstream file(FILE_CHAT_NAME);
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    std::cout << content << std::endl;

    std::thread message_input(
        user_input,
        FILE_CHAT_NAME,
        USER_SYMBOL,
        sender);

    message_input.join();

    return 0;
}