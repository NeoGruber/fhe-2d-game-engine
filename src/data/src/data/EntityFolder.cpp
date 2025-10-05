//
// Created by neo on 1/5/25.
//

#include "data/EntityFolder.hpp"

data::EntityFolder::EntityFolder() : owner_(nullptr), entities_(new EntityList()) {}

data::EntityFolder::EntityFolder(Sector* owner) : owner_(owner), entities_(new EntityList()) {}

void data::EntityFolder::AddEntity(Entity& entity) { entities_->PushBack(entity); }

void data::EntityFolder::RemoveEntity(Entity& entity) { entities_->Erase(entity); }

data::EntityList* data::EntityFolder::GetEntities() { return entities_; }
