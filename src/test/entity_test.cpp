#include "entity_test.h"
#include "entity_allocator.h"
#include "entity_manager.h"
#include <iostream>
#include <memory>


MAKE_TEST(InitTest){
  TEST_START();
  EntityManager entity_manager;
  LOG << "Testing incremental IDs for entities" << std::endl;

  Entity entity = entity_manager.createEntity();
  uint32_t first_id = entity.getId();
  CHECK_EQ(entity.getId(), first_id);

  Entity entity2 = entity_manager.createEntity();
  CHECK_EQ(entity2.getId(), first_id+1);
  Entity entity3(entity2);
  CHECK_EQ(entity3.getId(), first_id+1);
  CHECK_EQ(entity2.getId(), first_id+1);
  Entity entity4 = entity_manager.createEntity();
  CHECK_EQ(entity4.getId(), first_id+2);
}

MAKE_TEST(BasicIterationTest){
  TEST_START();
  EntityManager entity_manager;
  entity_manager.clear();

  Entity entity1 = entity_manager.createEntity();
  uint32_t first_id = entity1.getId();
  Entity entity2 = entity_manager.createEntity();
  Entity entity3 = entity_manager.createEntity();

  uint32_t idx = 0;
  for(auto it : entity_manager){
    CHECK_EQ(it.getId(), idx+first_id);
    idx+=1;
  }

}

MAKE_TEST(PositionComponentTest){
  TEST_START();
  EntityManager entity_manager;
  entity_manager.clear();

  Entity entity1 = entity_manager.createEntity();
  uint32_t first_id = entity1.getId();
  entity_manager.addComponent<PositionComponent>(entity1, 
      { glm::vec3(static_cast<float>(first_id)) });

  Entity entity2 = entity_manager.createEntity();
  entity_manager.addComponent<PositionComponent>(entity2, 
      { glm::vec3(static_cast<float>(first_id+1)) });

  Entity entity3 = entity_manager.createEntity();
  entity_manager.addComponent<PositionComponent>(entity3, 
      { glm::vec3(static_cast<float>(first_id+2)) });

  uint32_t idx = 0;
  for(auto it : entity_manager){
    CHECK_EQ(it.getId(), idx+first_id);

    PositionComponent position = entity_manager.getComponent<PositionComponent>(it);
    float pos = position.position.x;
    CHECK_EQ(pos, idx+first_id);

    idx+=1;
  }
}

MAKE_TEST(ViewListTest){
  TEST_START();
  EntityManager entity_manager;
  entity_manager.clear();

  Entity entity1 = entity_manager.createEntity();
  Entity entity2 = entity_manager.createEntity();
  Entity entity3 = entity_manager.createEntity();
  Entity entity4 = entity_manager.createEntity();
  uint32_t first_id = entity1.getId();

  entity_manager.addComponent<PositionComponent>(entity2, 
      { glm::vec3(static_cast<float>(first_id+1)) });
  entity_manager.addComponent<PositionComponent>(entity2, 
      { glm::vec3(static_cast<float>(first_id+2)) });
  
  // Create the view
  using EntityView = EntityManager::EntityView;
  EntityView eview = 
    entity_manager.createEntityView<PositionComponent>();

  for(auto it = eview.begin(); it != eview.end(); it++){
    bool matches = (*it == entity2 || *it == entity4);
    bool not_matches = (*it != entity1 && *it != entity3);

    CHECK_TRUE(matches);
    CHECK_TRUE(not_matches);
  }
}


MAKE_TEST(EntityTypesTest){
  TEST_START();

  EntityManager entity_manager;
  entity_manager.clear();
  Entity entity_position = entity_manager.createEntity();
  Entity entity_transform = entity_manager.createEntity();
  Entity entity_shader = entity_manager.createEntity();
  Entity entity_mesh = entity_manager.createEntity();
  Entity entity_light = entity_manager.createEntity();
  Entity entity_light_angle = entity_manager.createEntity();
  Entity entity_light_direction = entity_manager.createEntity();
  Entity entity_camera = entity_manager.createEntity();
  Entity entity_render = entity_manager.createEntity();

  entity_manager.addComponent<PositionComponent>(entity_position, {});
  entity_manager.addComponent<TransformComponent>(entity_transform, {});
  entity_manager.addComponent<ShaderComponent>(entity_shader, {});
  entity_manager.addComponent<MeshComponent>(entity_mesh, {});
  entity_manager.addComponent<LightComponent>(entity_light, {});
  entity_manager.addComponent<LightDirectionComponent>(entity_light_direction, {});
  entity_manager.addComponent<LightAngleComponent>(entity_light_angle, {});
  entity_manager.addComponent<CameraComponent>(entity_camera, {});
  entity_manager.addComponent<RenderComponent>(entity_render, {});

  try{
    entity_manager.getComponent<PositionComponent>(entity_position);
  } catch(...){
    LOG << "Failed to get position entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<TransformComponent>(entity_transform);
  } catch(...){
    LOG << "Failed to get transform entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<ShaderComponent>(entity_shader);
  } catch(...){
    LOG << "Failed to get shader entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<MeshComponent>(entity_mesh);
  } catch(...){
    LOG << "Failed to get mesh entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<LightComponent>(entity_light);
  } catch(...){
    LOG << "Failed to get light entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<LightAngleComponent>(entity_light_angle);
  } catch(...){
    LOG << "Failed to get light angle entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<LightDirectionComponent>(entity_light_direction);
  } catch(...){
    LOG << "Failed to get light direction entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<CameraComponent>(entity_camera);
  } catch(...){
    LOG << "Failed to get camera entity." << std::endl;
    CHECK_TRUE(false);
  }

  try{
    entity_manager.getComponent<RenderComponent>(entity_render);
  } catch(...){
    LOG << "Failed to get render entity." << std::endl;
    CHECK_TRUE(false);
  }

}

MAKE_TEST(EntityTypesTest2){
  TEST_START();

  EntityManager entity_manager;
  entity_manager.clear();
  Entity entity = entity_manager.createEntity();
  Entity entity2 = entity_manager.createEntity();

  entity_manager.addComponent<PositionComponent>(entity, {});
  entity_manager.addComponent<TransformComponent>(entity, {});
  entity_manager.addComponent<ShaderComponent>(entity, {});
  entity_manager.addComponent<MeshComponent>(entity, {});
  entity_manager.addComponent<LightComponent>(entity, {});
  entity_manager.addComponent<LightDirectionComponent>(entity, {});
  entity_manager.addComponent<LightAngleComponent>(entity, {});
  entity_manager.addComponent<CameraComponent>(entity, {});
  entity_manager.addComponent<RenderComponent>(entity, {});

  // Check position component
  using EntityView = EntityManager::EntityView;
  EntityView eview = 
    entity_manager.createEntityView<PositionComponent>();
  size_t count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check transform component
  eview = entity_manager.createEntityView<TransformComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check shader component
  eview = entity_manager.createEntityView<ShaderComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check mesh component
  eview = entity_manager.createEntityView<MeshComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check light component
  eview = entity_manager.createEntityView<LightComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check light direction component
  eview = entity_manager.createEntityView<LightDirectionComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check light angle component
  eview = entity_manager.createEntityView<LightAngleComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check camera component
  eview = entity_manager.createEntityView<CameraComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);

  // check render component
  eview = entity_manager.createEntityView<RenderComponent>();
  count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);
}

MAKE_TEST(EntityTypesTest3){
  TEST_START();

  EntityManager entity_manager;
  entity_manager.clear();
  Entity entity = entity_manager.createEntity();

  entity_manager.addComponent<PositionComponent>(entity, {});
  entity_manager.addComponent<TransformComponent>(entity, {});
  entity_manager.addComponent<ShaderComponent>(entity, {});
  entity_manager.addComponent<MeshComponent>(entity, {});
  entity_manager.addComponent<LightComponent>(entity, {});
  entity_manager.addComponent<LightDirectionComponent>(entity, {});
  entity_manager.addComponent<LightAngleComponent>(entity, {});
  entity_manager.addComponent<CameraComponent>(entity, {});
  entity_manager.addComponent<RenderComponent>(entity, {});

  // Check position component
  using EntityView = EntityManager::EntityView;
  EntityView eview = 
    entity_manager.createEntityView<
      PositionComponent, 
      TransformComponent,
      ShaderComponent,
      LightComponent,
      LightDirectionComponent,
      LightAngleComponent,
      CameraComponent,
      RenderComponent>();
  size_t count = 0;
  for(auto entity_ptr = eview.begin(); entity_ptr != eview.end(); entity_ptr++){
    count++;
  }
  CHECK_EQ(count, 1);
}

void set_entity_tests(){
  TEST(EntityTestSuite, InitTest);
  TEST(EntityManagerSuite, BasicIterationTest);
  TEST(EntityManagerSuite, PositionComponentTest);
  TEST(EntityManagerSuite, ViewListTest);
  TEST(EntityManagerSuite, EntityTypesTest);
  TEST(EntityManagerSuite, EntityTypesTest2);
  TEST(EntityManagerSuite, EntityTypesTest3);
}
