#include <gazebo/gazebo.hh>

namespace gazebo
{
  class WorldPluginMyRobot : public WorldPlugin
  {
    public: WorldPluginMyRobot() : WorldPlugin()
            {
              // İşte hocanın istediği o meşhur çıktı:
              printf("Hello World! Welcome to Celil Ayyildiz's Gazebo World!\n");
            }

    public: void Load(physics::WorldPtr _world, sdf::ElementPtr _sdf)
            {
              // Dünya yüklendiğinde yapılacak diğer işlemler buraya gelebilir
            }
  };
  GZ_REGISTER_WORLD_PLUGIN(WorldPluginMyRobot)
}
