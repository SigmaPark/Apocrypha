#include "acp/Test_Convoy.hpp"
#include "acp/Test_Finally.hpp"
#include <algorithm>
#include <cstdlib>
#include <iterator>

auto main([[maybe_unused]] int const argc, [[maybe_unused]] char const *argv[])->int{
	bool const results[] = { acp::test::Test_Convoy::test(), acp::test::Test_Finally::test() };

	bool const  
		all_passed
		= std::find( std::begin(results), std::end(results), false ) == std::end(results)
	;

	return all_passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
