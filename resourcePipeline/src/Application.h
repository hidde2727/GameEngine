#ifndef ENGINE_RESOURCES_APPLICATION_H
#define ENGINE_RESOURCES_APPLICATION_H

#include "util/Log.h"
#include "util/FileManager.h"
#include "CommandArgs.h"

namespace Engine {

    class Application : public Util::FileChangeListener, public std::enable_shared_from_this<Application> {
    public:

        int Run(int c, char* v[]);

        void OnFileDeleted(const Util::File file) override final;
        void OnFileMoved(const Util::File file, const Util::File previousLocation) override final;
        void OnFileModified(const Util::File file) override final;
        void OnFileAdded(const Util::File file) override final;

    private:
        
    };

}

#endif