#include "Application.h"

namespace Engine {
	int EngineMain(int c, char* v[]) {
        std::shared_ptr<Application> application = std::make_shared<Application>();
        return application->Run(c, v);
	}
}

int main(int c, char* v[]) {
	return Engine::EngineMain(c, v);
}