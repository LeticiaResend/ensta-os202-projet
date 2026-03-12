#include "ant.hpp"
#include <iostream>
#include <algorithm>
#include "rand_generator.hpp"

double ant::m_eps = 0.;

void ant::advance( size_t i, pheronome& phen, const fractal_land& land, const position_t& pos_food, 
              const position_t& pos_nest,std::vector<int>& x, std::vector<int>& y, std::vector<int>& states, 
              std::vector<std::size_t>& seeds, std::size_t& cpteur_food)
{
    auto ant_choice = [&]() mutable { return rand_double( 0., 1., seeds[i] ); };
    auto dir_choice = [&]() mutable { return rand_int32( 1, 4, seeds[i]); };
    double consumed_time = 0.;
    // Tant que la fourmi peut encore bouger dans le pas de temps imparti
    while ( consumed_time < 1. ) {
        // Si la fourmi est chargée, elle suit les phéromones de deuxième type, sinon ceux du premier.
        int ind_pher = ( states[i] == 1 ? 1 : 0 );
        double choix = ant_choice( );

        int curr_x = x[i];
        int curr_y = y[i];

        double max_phen = std::max({
            phen(curr_x - 1, curr_y)[ind_pher],
            phen(curr_x + 1, curr_y)[ind_pher],
            phen(curr_x, curr_y - 1)[ind_pher],
            phen(curr_x, curr_y + 1)[ind_pher]
        });

        int next_x = curr_x;
        int next_y = curr_y;
                                     
        if ( ( choix > m_eps ) || ( max_phen <= 0. ) ) {
            do {
                next_x = curr_x;
                next_y = curr_y;

                int d = dir_choice();
                if ( d==1 ) next_x  -= 1;
                if ( d==2 ) next_y -= 1;
                if ( d==3 ) next_x  += 1;
                if ( d==4 ) next_y += 1;

            } while ( phen(next_x, next_y)[ind_pher] == -1 );
        } else {
            // On choisit la case où le phéromone est le plus fort.
            if ( phen( next_x - 1, next_y )[ind_pher] == max_phen )
                next_x -= 1;
            else if ( phen( next_x + 1, next_y )[ind_pher] == max_phen )
                next_x += 1;
            else if ( phen( next_x, next_y - 1 )[ind_pher] == max_phen )
                next_y -= 1;
            else  // if (phen(new_pos_ant.first,new_pos_ant.second+1)[ind_pher] == max_phen)
                next_y += 1;
        }
        consumed_time += land( next_x, next_y );
        phen.mark_pheronome( {next_x, next_y} );

        x[i] = next_x;
        y[i] = next_y;

        if ( x[i] == pos_nest.x && y[i] == pos_nest.y ) {
            if ( states[i] == 1 ) { // if loaded 
                cpteur_food += 1;
            }
            states[i] = 0; // set unloaded 
        }
        if ( x[i] == pos_food.x && y[i] == pos_food.y ) {
            states[i] = 1; // set loaded
        }
    }
}