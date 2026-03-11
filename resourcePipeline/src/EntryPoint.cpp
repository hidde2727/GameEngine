#include "Application.h"

namespace Engine {
	int EngineMain(int c, char* v[]) {
        Application application;
        return application.Run(c, v);
	}
}

int main(int c, char* v[]) {
	return Engine::EngineMain(c, v);
}