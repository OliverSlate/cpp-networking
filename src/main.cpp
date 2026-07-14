#include <net_common.hpp>
#include <discovery_agent.hpp>

int main()
{
    DiscoveryAgent discovery;

    for (const auto& address : discovery.discover())
    {
        std::cout << address.to_string() << '\n';
    }

    return 0;
}
