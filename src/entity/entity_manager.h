#ifndef _ENTITY_MANAGER_H_
#define _ENTITY_MANAGER_H_ 1

#include <vector>
#include <initializer_list>
#include <typeindex>
#include <map>
#include <exception>
#include <memory>
#include "entity.h"
#include "component_pool.h"

#include "position_component.h"
#include "transform_component.h"
#include "shader_component.h"
#include "mesh_component.h"
#include "light_component.h"
#include "light_direction_component.h"
#include "light_angle_component.h"
#include "camera_component.h"
#include "render_component.h"
#include "texture_component.h"
#include "camera_movement_queue_component.h"

class EntityManager{

public:

  using container=std::vector<Entity>;
  using iterator=typename container::iterator;
  using const_iterator=typename container::const_iterator;

  class EntityView{
    private:
      friend EntityManager;
      EntityView(std::vector<Entity>);
      EntityView(const EntityView& other){
        this->view_list = other.getViewList();
      }

    public:

      iterator begin();
      iterator end();
      const_iterator begin() const;
      const_iterator end() const;
      inline std::vector<Entity> getViewList() const { return view_list; }

    private:
      std::vector<Entity> view_list;

  };

  EntityManager();

  Entity createEntity();

  template <typename T>
  void addComponent(const Entity& entity, T component){
    std::type_index key(typeid(T));
    // Check if this component is in the pool
    if (component_pools.find(key) == component_pools.end()) {
      component_pools[key] = std::make_shared<ComponentPool<T>>();
    }

    // Add the component to the pool
    (*dynamic_cast<ComponentPool<T>*>(component_pools.at(key).get()))[entity] = component;
  }

  template <typename T>
  T& getComponent(const Entity& entity){
    std::type_index key(typeid(T));
    // Check if this component pool has been created
    if (component_pools.find(key) == component_pools.end()) {
      throw std::runtime_error("Component pool has not been created");
    }

    return dynamic_cast<ComponentPool<T>*>(component_pools.at(key).get())->at(entity);
  }

  template <typename T>
  T getComponent(const Entity& entity) const{
    std::type_index key(typeid(T));
    // Check if this component pool has been created
    if (component_pools.find(key) == component_pools.end()) {
      throw std::runtime_error("Component pool has not been created");
    }

    return dynamic_cast<ComponentPool<T>*>(component_pools.at(key).get())->at(entity);
  }

  // Iterator functions
  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;

  void clear();
  
  // get the entity view
  template <typename ...Components>
  EntityView createEntityView() {
    static_assert(sizeof...(Components) > 0);

    std::vector<Entity> view_list; 
    for(auto entity : entity_list){
      if((hasEntityType<Components>(entity) && ...)){
        view_list.push_back(entity);
      }
    }

    return EntityManager::EntityView(view_list);
  }


  template <typename T>
  bool hasEntityType(const Entity& entity){
    std::type_index key = std::type_index(typeid(T));
    return dynamic_cast<ComponentPool<T>*>(component_pools.at(key).get())->contains(entity);
  }


private:

  std::vector<Entity> entity_list;
  std::map<std::type_index, std::shared_ptr<IComponentPool>> component_pools;
};

#endif
