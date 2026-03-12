// ant.hpp
#ifndef _ANT_HPP_
# define _ANT_HPP_
# include <utility>
# include <vector>
# include "pheronome.hpp"
# include "fractal_land.hpp"
# include "basic_types.hpp"

class ant
{
public:
    /**
     * Une fourmi peut être dans deux états possibles : chargée ( elle porte de la nourriture ) ou non chargée
     */
    enum state { unloaded = 0, loaded = 1 };
    ant(const position_t& pos, std::size_t seed ) : m_state(unloaded), m_position(pos)
    {} 
    ant(const ant& a) = default;
    ant( ant&& a ) = default;
    ~ant() = default;

    static void set_exploration_coef(double eps) { m_eps = eps; }

    static void advance( size_t i, pheronome& phen, const fractal_land& land, const position_t& pos_food, 
                  const position_t& pos_nest,std::vector<int>& x, std::vector<int>& y, std::vector<int>& states, 
                  std::vector<std::size_t>& seeds, std::size_t& cpteur_food);

private:
    static double m_eps; // Coefficient d'exploration commun à toutes les fourmis.
    std::size_t m_seed;
    state m_state;
    position_t m_position;
};

#endif