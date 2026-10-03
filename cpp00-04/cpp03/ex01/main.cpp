#include "ScavTrap.hpp"

/*
 * HOW SCAVTRAP WORKS (ex01):
 * ---------------------------
 * Initial Stats: 100 HP, 50 Energy, 20 Attack Damage
 *
 * attack()     -> Costs 1 energy (needs HP > 0 and Energy > 0)
 * takeDamage() -> Reduces HP by amount (no energy cost)
 * beRepaired() -> Costs 1 energy, adds amount to HP
 * guardGate()  -> ScavTrap unique ability (Gate keeper mode)
 *
 * Key difference from ClapTrap:
 * ScavTrap starts much stronger and has its own attack() message + guardGate().
 */

static void printStatus(const ScavTrap &robot) {
    std::cout << robot.getName()
              << " | HP: " << robot.getHitPoints()
              << " | Energy: " << robot.getEnergyPoints()
              << " | AD: " << robot.getAttackDamage()
              << std::endl;
}

int main() {
    ScavTrap guard("Guardian");

    // Initial status
    printStatus(guard);

    // Basic actions
    guard.attack("Enemy");
    guard.takeDamage(30);
    guard.beRepaired(15);
    printStatus(guard);

    std::cout << std::endl << "ScavTrap special ability:" << std::endl;
    guard.guardGate();

    // Drain energy
    int energy = guard.getEnergyPoints();
    for (int i = 0; i < energy; i++) {
        guard.attack("Enemy");
        std::cout << "Energy left: " << guard.getEnergyPoints() << std::endl;
    }
    printStatus(guard);

    // Try actions with no energy
    guard.attack("Enemy");      // should fail (0 energy)
    guard.beRepaired(10);         // should fail (0 energy)

    // Destroy ScavTrap and try again
    guard.takeDamage(200);        // HP goes to 0
    guard.attack("Enemy");      // should fail (dead)
    guard.guardGate();            // current implementation still prints the mode message
    printStatus(guard);

    return 0;
}

//Main differences from ex00 to ex01:
//Ex00: Attack Damage is 0 and when the ClapTrap is attack()ed then it will only lose enegy and not HP
//      Attack cant have any effect directly on HP, but each Attack can reduce Energy.
//Ex01: Attack Damage is 20 and when ScavTrap is attack()ed then it will lose HP and energy.
//      Attack will directly reduce the HP.