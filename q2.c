#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets)
{
    if(fuel <=0)
    {
        return 1;
    }
    if(planet == totalPlanets)
    {
        return 0;
    }

    int planetboost = recharge - consumption;
    fuel = fuel + planetboost;

    if(planet%4 == 0)
    {
        fuel = fuel + solarBonus;
    }


    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    return calculateFuel(fuel,consumption,recharge,solarBonus,planet + 1,totalPlanets);
}

int main(){

    int fuel = 20000;
    int consumption = 1000;
    int recharge = 200;
    int solarbonus = 400;
    int planet = 1;
    int totalplanets = 40;

    printf("\nFuel consumption: \n");
    int decision = calculateFuel(fuel, consumption, recharge, solarbonus, planet, totalplanets);

    if(decision == 1)
    {
        printf("\nNot enough fuel.\n");
    }
    else
    {
        printf("\nSufficient fuel.\n");
    }
    
}