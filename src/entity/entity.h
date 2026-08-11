#ifndef _ENTITY_H_
#define _ENTITY_H_ 1

#include <cstdint>

class EntityManager;

class Entity{

public:

  Entity(const Entity& other);
  Entity& operator=(const Entity& other);
  inline uint32_t getId() const { return id; }

private:

  uint32_t id;
  friend EntityManager;
  Entity();

};

bool operator==(const Entity& lhs, const Entity& rhs);
bool operator!=(const Entity& lhs, const Entity& rhs);

#endif 
