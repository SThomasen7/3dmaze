#ifndef _COMPONENT_POOL_H_
#define _COMPONENT_POOL_H_ 1

#include <cstdint>
#include <unordered_map>
#include <vector>
#include "entity.h"

class IComponentPool {
public:
    virtual ~IComponentPool() = default;
    virtual void clear() = 0;
};

template <typename T>
class ComponentPool : public IComponentPool{

public:
  ComponentPool(){ }

  inline void add(Entity entity, T component){
    entity_map[entity.getId()] = component;
  }

  inline void erase(Entity entity){
    entity_map.erase(entity.getId());
  }

  inline T at(Entity entity) const{
    return entity_map.at(entity.getId());
  }

  inline T& at(Entity entity){
    return entity_map.at(entity.getId());
  }

  inline bool contains(Entity entity){
    return entity_map.find(entity.getId()) != entity_map.end();
  }

  // bracket operator
  T & operator[](Entity entity) {
    return entity_map[entity.getId()];
  }

  inline void clear() override{
    entity_map.clear();
  }


private:

  std::unordered_map<uint32_t, T> entity_map;

};

#endif 
