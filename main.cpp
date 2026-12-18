#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
#include <thread>
#include <vector>
#include <filesystem>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <limits>

using namespace std;
using namespace chrono;
using namespace this_thread;

bool sec() {
    #ifdef _WIN32
        cerr << "This Sorter is only for linux" << endl;
        return 1; 
    #endif

    return 0;
}

string gethomepath() {
    #if defined (__linux__) || defined(__APPLE__) || defined(__MACH__)
        const char* username = getenv("HOME");
        return username ? string(username) : "/tmp";
    #elif defined (_WIN32)
        return "not supported";
    #else
        return "";
    #endif
}

string category_for_ext(const string& ext) {
    if (ext == ".wav" || ext == ".mp3" || ext == ".mp4" ||
        ext == ".webm" || ext == ".mov" || ext == ".mkv" ||
        ext == ".avi") {
            return "Video";
    }

    if (ext == ".txt" || ext == ".text" || ext == ".md" ||
        ext == ".log" || ext == ".rst" || ext == ".csv" ||
        ext == ".json" || ext == ".log" || ext == ".yml" || 
        ext == ".ini" || ext == ".toml") {
            return "Documents";
    }

    else if (ext == ".png"  || ext == ".jpg" || ext == ".png" 
          || ext == ".jpeg" || ext == ".jpe" || ext == ".webp" ||
             ext == ".tiff" || ext == ".svg" || ext == ".sh") {
                return "Pictures";
    }

    return "";
}

string OS_NAME() {
    #if defined (__linux__)
        return "linux";
    #elif defined(__APPLE__) || defined(__MACH__)
        return "IOS";
    #else
        return "unsuported";
    #endif
}

int main()
{
    sec();

    string len(55, '=');
    string name;
    string os;
    string folder_path;

    cout << len << endl;
    cout << "\033[1;0m" << "Welcome to the File Sorter, Its time to Sort your files!!" << "\033[0m" << endl;
    cout << len << endl;
    sleep_for(milliseconds(1500));

    cout << endl;
    cout << "What is your name sir: ";
    getline(cin, name);

    cout << "Okay " << name << endl;
    sleep_for(milliseconds(300));
    cout << "what is your OS called " + OS_NAME() + "(y / n): ";
    

    while (true) {
        cin >> os;

        if (os == "y") {
            cout << "then lets start" << endl;
            break;
        } else if (os == "n") {
            cout << "Bruh!";
            return 0;
        } else {
            cout << "Invalid charcater!" << endl;
            cout << "Tty again: ";
        }
    }

    cout << boolalpha;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "What Folder you want to Sort? (Path): ";
    getline(cin, folder_path);

    filesystem::path home = gethomepath();
    filesystem::path target;

    if (folder_path == "~") {
        target = home;
    } else if (folder_path.rfind("~/", 0 ) == 0) {
        target = home / folder_path.substr(2);
    } else {
        target = folder_path;
        if (target.is_relative() && !home.empty()) {
            target = home / target;
        }
    }

    error_code ec;

    if(!filesystem::exists(target, ec) || ec) {
        cout << "Folder not extists!!!!" << endl;
    } else {
        for(const auto& entry : filesystem::directory_iterator(target, ec)) {
            if (ec) break;
            if (!entry.is_regular_file()) continue;

            string ext = entry.path().extension().string();
            transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
                return tolower(c);
            });

            string category = category_for_ext(ext);

            if (category.empty()) continue;

            filesystem::path dest_dir = target / category;
            filesystem::create_directories(dest_dir, ec);

            filesystem::path dst = dest_dir / entry.path().filename();
            filesystem::rename(entry.path(), dst, ec);
        }
    }

    return 0;

}