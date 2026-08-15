#include "entity_manager.h"

using std::initializer_list;
using std::type_index;

EntityManager::EntityManager() {}

Entity EntityManager::createEntity(){
  Entity entity;
  entity_list.push_back(entity);
  return entity;
}

EntityManager::iterator EntityManager::begin(){
  return entity_list.begin();
}

EntityManager::iterator EntityManager::end(){
  return entity_list.end();
}

EntityManager::const_iterator EntityManager::begin() const{
  return entity_list.begin();
}

EntityManager::const_iterator EntityManager::end() const{
  return entity_list.end();
}

void EntityManager::clear(){
  for(auto it = component_pools.begin(); it != component_pools.end(); it++){
    (it->second)->clear(); 
  }
}

EntityManager::EntityView::EntityView(std::vector<Entity> entity_list) : view_list(entity_list){ }

EntityManager::iterator EntityManager::EntityView::begin(){
  return view_list.begin();
}

EntityManager::iterator EntityManager::EntityView::end(){
  return view_list.end();
}

EntityManager::const_iterator EntityManager::EntityView::begin() const{
  return view_list.begin();
}

EntityManager::const_iterator EntityManager::EntityView::end() const{
  return view_list.end();
}
