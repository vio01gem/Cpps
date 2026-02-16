#include "Weapon.hpp"
#include "HumanA.hpp"
#include "HumanB.hpp"

int main() {

    {
        Weapon club("crude spiked club");

        HumanA bob("Bob", club);
        bob.attack();
        club.setType("some other type of club");
        bob.attack();
    }
    {
        Weapon club = Weapon("crude spiked club");
        
        HumanB jim("Jim");
        jim.setWeapon(club);
        jim.attack();
        club.setType("some other type of club");
        jim.attack();
    }

    return 0;
}
// just a test case to check the functionality of the HumanB classes with the Weapon class.

    // {
    //     Weapon club("crude spiked club");
    //     HumanB jim("Jim");
    //     jim.attack(); // no weapon set yet
    //     jim.setWeapon(club); // set the weapon for Jim
    //     jim.attack(); // Jim attacks with the club
    //     club.setType("some other type of club"); // change the club's type, which should affect Jim's attack since he holds a pointer to the club
    //     jim.attack();
    // }
