#ifndef ENGINE_LAYERABLE_H
#define ENGINE_LAYERABLE_H

#include "core/PCH.h"
#include "core/Layer.h"

namespace Engine {

    class Layerable : public Layer {
    public:

        Layerable(const Game* game);

        void AddLayer(const Layer&& layer);
        void RemoveLayer();//?????
    
    private:
        Layerable* _parent;
        std::vector<Layer> _layers;
    };

}

#endif