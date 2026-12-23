#include "Test_Convoy.hpp"
#include "acp/Convoy.hpp"
#include <type_traits>
#include <utility>

namespace{
	namespace inner{
		void Intro();
		void Construction();
		void Read_Only_Access();
		void Move_Between_Convoys();
		void Move_From_Const_Convoy();
		void Assignment();
		void Outro();
	}
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

void inner::Intro(){
	h2u::mdo
	<< h2u::Title(L"Introduction")
	<< L"acp::Convoy<T> holds a T that is read through const access only, yet can still be "
	<< L"moved out, even from a const Convoy. C++ has no member that is const and movable at "
	<< L"the same time: a const member blocks the move assignment of its class, and a non-const "
	<< L"member can be modified by anyone. Convoy fills that gap."
	<< h2u::newl
	<< L"Copying is disabled. A Convoy that has been moved from is empty: "
	<< L"has_value, operator bool and get report it, "
	<< L"and dereferencing it stops the program with an assertion in a Debug build."
	<< h2u::empty_line;
}

void inner::Construction(){
	h2u::mdo
	<< h2u::Title(L"Construction")
	<< L"A Convoy is constructed from an rvalue of T only. "
	<< L"Constructing from an lvalue or copying a Convoy does not compile." << h2u::newl;

	BEGIN_CODE_BLOCK(construction_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> const cvy = Specimen{ 3 };

	H2U_ASSERT(*cvy == 3 && *cvy == Specimen::State::MOVE_CONSTRUCTION);

	Specimen s{ 4 };
	acp::Convoy<Specimen> const moved_in( std::move(s) );

	H2U_ASSERT(*moved_in == 4 && s == Specimen::State::MOVE_AWAY);

	static_assert(!std::is_constructible_v< acp::Convoy<Specimen>, Specimen const & >);
	static_assert(!std::is_constructible_v< acp::Convoy<Specimen>, Specimen & >);
	static_assert(!std::is_copy_constructible_v< acp::Convoy<Specimen> >);
	static_assert(!std::is_copy_assignable_v< acp::Convoy<Specimen> >);
	END_CODE_BLOCK_AND_LOAD(construction_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Read_Only_Access(){
	h2u::mdo
	<< h2u::Title(L"Read-Only Access")
	<< L"operator*, operator-> and get expose the held value as T const. "
	<< L"has_value and operator bool tell whether the Convoy still holds its value." << h2u::newl;

	BEGIN_CODE_BLOCK(read_only_access_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> const cvy = Specimen{ 3 };

	static_assert( std::is_same_v<decltype(*cvy), Specimen const &> );
	static_assert( std::is_same_v<decltype(cvy.get()), Specimen const *> );
	static_assert( std::is_same_v<decltype(cvy.operator->()), Specimen const *> );

	H2U_ASSERT( cvy->value() == 3 && *cvy.get() == 3 && cvy.has_value() && static_cast<bool>(cvy) );
	END_CODE_BLOCK_AND_LOAD(read_only_access_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Move_Between_Convoys(){
	h2u::mdo
	<< h2u::Title(L"Move Between Convoys")
	<< L"Moving a Convoy moves the held T and leaves the source empty. "
	<< L"Moving an empty Convoy gives an empty Convoy." << h2u::newl;

	BEGIN_CODE_BLOCK(move_between_convoys_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> src = Specimen{ 3 };
	acp::Convoy<Specimen> const dst = std::move(src);

	H2U_ASSERT(
		*dst == 3 && *dst == Specimen::State::MOVE_CONSTRUCTION
		&& !src.has_value() && src.get() == nullptr
	);

	acp::Convoy<Specimen> const from_empty = std::move(src);

	H2U_ASSERT(!from_empty && !src);

	END_CODE_BLOCK_AND_LOAD(move_between_convoys_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Move_From_Const_Convoy(){
	h2u::mdo
	<< h2u::Title(L"Move From a Const Convoy")
	<< L"A const Convoy can be moved from as well. "
	<< L"The held T is moved by its move constructor and the const source becomes empty."
	<< h2u::newl;

	BEGIN_CODE_BLOCK(move_from_const_convoy_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> const cvy = Specimen{ 5 };
	acp::Convoy<Specimen> const taken = std::move(cvy);

	static_assert(std::is_constructible_v< acp::Convoy<Specimen>, acp::Convoy<Specimen> const && >);

	H2U_ASSERT(*taken == 5 && *taken == Specimen::State::MOVE_CONSTRUCTION && !cvy);
	END_CODE_BLOCK_AND_LOAD(move_from_const_convoy_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Assignment(){
	h2u::mdo
	<< h2u::Title(L"Assignment")
	<< L"A Convoy accepts an rvalue of T or another Convoy by move assignment. "
	<< L"Assigning to an empty Convoy fills it again. Assigning an lvalue of T does not compile."
	<< h2u::newl;

	BEGIN_CODE_BLOCK(assignment_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> a = Specimen{ 1 };
	acp::Convoy<Specimen> b = Specimen{ 2 };

	a = Specimen{ 7 };

	H2U_ASSERT(*a == 7 && *a == Specimen::State::MOVE_ASSIGNMENT && a);

	a = std::move(b);

	H2U_ASSERT(*a == 2 && *a == Specimen::State::MOVE_ASSIGNMENT && !b);

	b = Specimen{ 9 };

	H2U_ASSERT(*b == 9 && b);

	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> &, Specimen & >);
	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> &, Specimen const & >);
	END_CODE_BLOCK_AND_LOAD(assignment_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Outro(){}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

H2U_HOW2USE_TESTS(acp::test::Test_, Convoy, /**/){
	inner::Intro, inner::Construction, inner::Read_Only_Access, inner::Move_Between_Convoys,
	inner::Move_From_Const_Convoy, inner::Assignment, inner::Outro
};
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
