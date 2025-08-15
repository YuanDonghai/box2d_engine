#include "box2d_session.h"
B2DSession::B2DSession()
{
    // 1. 创建世界
    b2Vec2 gravity(0.0f, 0.0f);
    m_world = new b2World(gravity);


}
B2DSession::~B2DSession()
{

}

void B2DSession::Step()
{
    m_world->Step(1.f / 60.f, 6, 2);
    //b2Vec2 position2 = smallCircleBody->GetPosition();
  
   // std::cout << "smallCircleBody: (" << position2.x << ", " << position2.y << ")" << std::endl;
}

void B2DSession::add_test()
{
    /*
    b2CircleShape smallCircle;
    smallCircle.m_radius = 10.0f;
    b2FixtureDef smallCircleDef;
    smallCircleDef.shape = &smallCircle;
    smallCircleDef.density = 1.0f;
    smallCircleDef.friction = 0.3f;
    b2BodyDef smallCircleBodyDef;
    smallCircleBodyDef.type = b2_dynamicBody;
    smallCircleBodyDef.position.Set(10.0f, 10.0f); // 设置在小圆形的中心位置，位于大圆形内部  
    smallCircleBody = m_world->CreateBody(&smallCircleBodyDef);
    smallCircleBody->CreateFixture(&smallCircleDef);
    */
    // 定义小球的数量
    const int numSmallCircles = 20;

    // 定义小球的半径和物理属性
    float smallRadius = 10.0f;
    float density = 1.0f;
    float friction = 0.3f;

    // 定义初始位置（可以随机或按网格排列）
    float startX = 100.0f;
    float startY = 50.0f;
    float spacing = 30.0f; // 小球之间的间距

    // 创建 10 个小球
    for (int i = 0; i < numSmallCircles; i++) {
        // 1. 定义形状（圆形）
        b2CircleShape smallCircle;
        smallCircle.m_radius = smallRadius;

        // 2. 定义物理属性（密度、摩擦力）
        b2FixtureDef smallCircleDef;
        smallCircleDef.shape = &smallCircle;
        smallCircleDef.density = density;
        smallCircleDef.friction = friction;

        // 3. 定义刚体（动态物体）
        b2BodyDef smallCircleBodyDef;
        smallCircleBodyDef.type = b2_dynamicBody;

        // 4. 设置位置（可以随机或按网格排列）
        float posX = startX + (i % 10) * spacing; // 每行 5 个
        float posY = startY + (i / 10) * spacing; // 换行
        smallCircleBodyDef.position.Set(posX, posY);

        // 5. 创建刚体并附加形状
        b2Body* smallCircleBody = m_world->CreateBody(&smallCircleBodyDef);
        smallCircleBody->CreateFixture(&smallCircleDef);
    }

}