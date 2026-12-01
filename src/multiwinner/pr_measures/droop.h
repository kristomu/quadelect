#include "measure.h"

#include <vector>

// A Droop-based proportionality measure: this checks how close the
// elected candidates are to the k/(n+1)-th quantiles of the voter
// positions.

// We should ideally draw from a normal and then check the proximity
// of the candidates to its quantiles, but let's see how well this
// works.

// This is only defined for one-dimensional distributions because
// there's no obvious way to define quantiles otherwise.

class spatial_droop_proportionality : public proportionality_measure {
	private:
		std::vector<double> candidates_pos;
		std::vector<double> sorted_voters_pos;

		double get_interpolated(
			std::vector<double> & in_vector, double idx) const;

	public:
		void prepare(const positions_election & p_e);
		double get_error(const council_t & outcome);
};
