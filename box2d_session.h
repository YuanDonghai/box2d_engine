#include <box2d/box2d.h>

struct UserData {
    b2Color color;
    bool is_solid;
};

class B2DSession
{
public:
    B2DSession();
    ~B2DSession();
    b2World* m_world;

    void AddBody();
    void Step();

    void add_test();
private:
    //  b2World* m_world;
    //  b2Body* smallCircleBody;
};