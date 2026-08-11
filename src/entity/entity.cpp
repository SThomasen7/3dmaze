#include "entity.h"
#include "entity_allocator.h"

Entity::Entity() : id(EntityAllocator::getNewId()){ }

Entity::Entity(const Entity& other) : id(other.getId()){ }

Entity& Entity::operator=(const Entity& other){
  id = other.getId();
  return *this;
}

bool operator==(const Entity& lhs, const Entity& rhs){
  return lhs.getId() == rhs.getId();
}

bool operator!=(const Entity& lhs, const Entity& rhs){
  return !(lhs == rhs);
}

