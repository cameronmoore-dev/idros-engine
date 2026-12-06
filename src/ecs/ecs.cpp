#include "ecs.h"

#include "enginecontext.h"
#include "utils/tagutils.h"

namespace idrs
{
    Entity ECS::create()
    {
        return m_entityManager.create();
    }

    void ECS::destroy(Entity entity)
    {
        m_entityManager.destroy(entity);
        m_componentManager.removeAll(entity);
    }

    void ECS::destroyAll()
    {
        m_entityManager.clear();
        m_componentManager.clear();
    }

    Entity ECS::getFirstEntityWithTag(const std::string &tag)
    {
        Entity entity = k_nullEntityID;
        g_engine->ecs.query<Tag>([&tag, &entity](Entity e, Tag &t)
        {
            if (TagUtils::compare(t, tag.c_str()))
            {
                entity = e;
                return;
            }
        });

        return entity;
    }
}
