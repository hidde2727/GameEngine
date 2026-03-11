#ifndef ENGINE_ENTITY_LAYER_H
#define ENGINE_ENTITY_LAYER_H

#include "core/PCH.h"
#include "core/Layer.h"
#include "core/Scene.h"

namespace Engine {

    class EntityLayer : public Layer {
    public:

        inline entt::entity CreateEntity() {
            entt::entity entity = _scene->CreateEntity();
            _entities.insert(entity);
            return entity;
        }
        template<class ... Ts>
        inline entt::entity CreateEntity(Ts&&...components) {
            entt::entity entity = _scene->CreateEntity(...components);
            _entities.push_back(entity);
            return entity;
        }
		template<class ComponentType>
		inline void AddComponent(const entt::entity entity, const ComponentType component) {
            _scene->AddComponent<ComponentType>(entity, component);
		}
        template<class T>
        inline void AddComponents(const entt::entity entity, T&& c) {
            _scene->AddComponent<T>(entity, component);
        }
        template<class T, class ... Ts>
        inline void AddComponents(const entt::entity entity, T&& c, Ts&&...others) {
            _scene->AddComponents<T>(entity, c, ..others);
        }
		template<class ComponentType>
		inline void SetComponent(const entt::entity entity, const ComponentType component) {
            _scene->SetComponent<ComponentType>(entity, component);
		}
        template<class ComponentType>
        inline bool HasComponent(const entt::entity entity) {
            return _scene->HasComponent<ComponentType>(entity);
        }
		template<class ComponentType>
		inline ComponentType& GetComponent(const entt::entity entity) {
            return _scene->GetComponent<ComponentType>(entity);
		}
        inline void DeleteEntity(const entt::entity entity) {
            _entities.erase(entity);
            return _scene->DeleteEntity(entity);
        }

    private:
        Scene* _scene;
        std::flat_set<entt::entity> _entities;
    };

}

#endif