#ifndef ENGINE_LAYER_H
#define ENGINE_LAYER_H

#include "core/PCH.h"

#include "renderer/Window.h"

#include "network/HTTP/Router.h"

namespace Engine {

    class Layerable;
    class Layer : Network::HTTP::Router {
    public:

        virtual void OnLayerStart() {}
        virtual void OnFrame(const float dt) {}
        virtual void OnLayerStop() {}
        virtual void LoadAssets() {}

        /// @name Asset loading
        ///@{
        /** 
         * Set a unique name to be used all the times the exact same assets are loaded.
         * This name will be used to check the correct cache location.
         * @warning Should only be called inside the LoadAssets function.
         */
        void SetAssetCacheName(const std::string name);
        /// @warning Should only be called inside the LoadAssets function
        AssetID LoadTextureFile(const std::string file);
        /// @warning Should only be called inside the LoadAssets function
        AssetID LoadQrCode(const std::string file);
        /// @warning Should only be called inside the LoadAssets function
        AssetID LoadTextFile(const std::string file, const Renderer::Characters characters, const std::initializer_list<uint32_t> sizes);
        ///@}

        /**
         * @brief Creates a route to this layer from the routing root
         * 
         * @param path The absolute path to use
         */
        void RouteFromRoot(const std::string path);

    private:
        Layerable* _parent;
        Game* _game;
    };

}

#endif