#include "Application.h"

namespace Engine {

    int Application::Run(int c, char* v[]) {
        CommandArgs args = CommandArgs::Load(c, v);

        Util::FileManager::Init({"./"}, "./cache");
        Util::File file = Util::FileManager::Get("cache");
        file.Create();

        if(args._watchDirectories) {
            LOG("Enter 'stop' to stop the file watching")
            Util::FileWatcher watcher;
            watcher.Add(file, shared_from_this());
            while(true) {
                std::string input;
                std::cin >> input;
                if(input == "stop" || input == "q" || input == "quit") break;
            }
        }

        return 0;
    }


    void Application::OnFileDeleted(const Util::File file) {
        LOG("File deleted: " + (std::string)file);
    }
    void Application::OnFileMoved(const Util::File file, const Util::File previousLocation) {
        LOG("File moved to: " + (std::string)file + " from " + (std::string)previousLocation);        
    }
    void Application::OnFileModified(const Util::File file) {
        LOG("File modified: " + (std::string)file);        
    }
    void Application::OnFileAdded(const Util::File file) {
        LOG("File added: " + (std::string)file);
    }

}