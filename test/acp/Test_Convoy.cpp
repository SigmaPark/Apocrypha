#include "Test_Convoy.hpp"
#include "acp/Convoy.hpp"
#include <type_traits>
#include <utility>

namespace{
	namespace inner{
		void Intro();
		void Construction();
		void Read_Only_Access();
		void Moving_Out();
		void Move_Construction();
		void Move_Assignment();
		void Preconditions();
		void Outro();
	}
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
void inner::Intro(){
	h2u::mdo
	<< h2u::Title(L"Introduction")
	<< L"acp::Convoy<T> holds a T that is read through const access only, yet can still be "
	<< L"moved out, even from a const Convoy. C++ has no member that is const and movable at "
	<< L"the same time: a const member blocks the move of its class, and a non-const "
	<< L"member can be modified by anyone. Convoy fills that gap."
	<< h2u::newl
	<< L"A Convoy is always born holding a value and is never copied. "
	<< L"The value leaves through move, or through the move construction of another Convoy. "
	<< L"Declaring a Convoy const pins it: its value can still leave through move, "
	<< L"but the Convoy itself can no longer be moved from or assigned to. "
	<< L"A Convoy whose value has left is like any moved-from object: "
	<< L"it is not read or moved again. It can be asked has_value, be move assigned a new "
	<< L"value, or be destroyed. A value that is still held is never overwritten."
	<< h2u::empty_line;
}

void inner::Construction(){
	h2u::mdo
	<< h2u::Title(L"Construction")
	<< L"A Convoy is constructed from an rvalue of T only. "
	<< L"Constructing from an lvalue, constructing without a value "
	<< L"or copying a Convoy does not compile." << h2u::newl;

	BEGIN_CODE_BLOCK(construction_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> const cvy = Specimen{ 3 };

	H2U_ASSERT(*cvy == 3 && *cvy == Specimen::State::MOVE_CONSTRUCTION);

	Specimen s{ 4 };
	acp::Convoy<Specimen> const moved_in( std::move(s) );

	H2U_ASSERT(*moved_in == 4 && s == Specimen::State::MOVE_AWAY);

	static_assert(!std::is_constructible_v< acp::Convoy<Specimen>, Specimen const & >);
	static_assert(!std::is_constructible_v< acp::Convoy<Specimen>, Specimen & >);
	static_assert(!std::is_default_constructible_v< acp::Convoy<Specimen> >);
	static_assert(!std::is_copy_constructible_v< acp::Convoy<Specimen> >);
	END_CODE_BLOCK_AND_LOAD(construction_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Read_Only_Access(){
	h2u::mdo
	<< h2u::Title(L"Read-Only Access")
	<< L"operator* and operator-> expose the held value as T const, "
	<< L"whether the Convoy itself is const or not." << h2u::newl;

	BEGIN_CODE_BLOCK(read_only_access_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> cvy = Specimen{ 3 };

	static_assert( std::is_same_v<decltype(*cvy), Specimen const &> );
	static_assert( std::is_same_v<decltype(cvy.operator->()), Specimen const *> );

	H2U_ASSERT(cvy->value() == 3 && *cvy == 3 && cvy.has_value());
	END_CODE_BLOCK_AND_LOAD(read_only_access_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Moving_Out(){
	h2u::mdo
	<< h2u::Title(L"Moving Out")
	<< L"move hands the held value out as T &&, even from a const Convoy. "
	<< L"It moves nothing by itself and never throws: "
	<< L"the receiver moves the T, exactly once. "
	<< L"After move the Convoy no longer holds a value, whether the result is received or not. "
	<< L"Discarding the result draws a compiler warning; "
	<< L"to give the value up on purpose, say so with a cast to void." << h2u::newl;

	BEGIN_CODE_BLOCK(moving_out_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> const cvy = Specimen{ 5 };

	static_assert( std::is_same_v<decltype(cvy.move()), Specimen &&> );
	static_assert( noexcept(cvy.move()) );

	Specimen const taken = cvy.move();

	H2U_ASSERT(taken == 5 && taken == Specimen::State::MOVE_CONSTRUCTION && !cvy.has_value());

	acp::Convoy<Specimen> const src = Specimen{ 6 };
	acp::Convoy<Specimen> const dst = src.move();

	H2U_ASSERT(
		*dst == 6 && *dst == Specimen::State::MOVE_CONSTRUCTION
		&& dst.has_value() && !src.has_value()
	);

	acp::Convoy<Specimen> const given_up = Specimen{ 7 };

	(void) given_up.move();

	H2U_ASSERT(!given_up.has_value());
	END_CODE_BLOCK_AND_LOAD(moving_out_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Move_Construction(){
	h2u::mdo
	<< h2u::Title(L"Move Construction")
	<< L"A new Convoy can be move constructed from a non-const one. "
	<< L"The held T is moved once and the source no longer holds a value. "
	<< L"This keeps a Convoy returnable from a function, "
	<< L"and keeps a class with a Convoy member move constructible. "
	<< L"A const Convoy is pinned: it cannot be the source, "
	<< L"and a class with a const Convoy member is not move constructible. "
	<< L"Its value leaves through move only." << h2u::newl;

	BEGIN_CODE_BLOCK(move_construction_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> cvy = Specimen{ 5 };
	acp::Convoy<Specimen> const taken = std::move(cvy);

	H2U_ASSERT(
		*taken == 5 && *taken == Specimen::State::MOVE_CONSTRUCTION
		&& taken.has_value() && !cvy.has_value()
	);

	struct Holder{
		static auto make_member()->acp::Convoy<Specimen>{
			acp::Convoy<Specimen> local = Specimen{ 8 };

			return local;
		}

		acp::Convoy<Specimen> member;
	};

	Holder h{ Holder::make_member() };
	Holder const moved = std::move(h);

	H2U_ASSERT(*moved.member == 8);

	struct Pinned_Holder{
		acp::Convoy<Specimen> const member;
	};

	acp::Convoy<Specimen> const pinned = Specimen{ 9 };
	acp::Convoy<Specimen> const moved_out = pinned.move();

	H2U_ASSERT(*moved_out == 9 && *moved_out == Specimen::State::MOVE_CONSTRUCTION);

	static_assert(std::is_move_constructible_v< acp::Convoy<Specimen> >);
	static_assert(!std::is_move_constructible_v< acp::Convoy<Specimen> const >);
	static_assert(std::is_move_constructible_v<Holder>);
	static_assert(!std::is_move_constructible_v<Pinned_Holder>);
	END_CODE_BLOCK_AND_LOAD(move_construction_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Move_Assignment(){
	h2u::mdo
	<< h2u::Title(L"Move Assignment")
	<< L"A non-const Convoy whose value has left can be move assigned a new one, "
	<< L"from an rvalue of T or from another non-const Convoy. "
	<< L"The held T is move assigned once, with no temporary in between, "
	<< L"so T has to be move assignable as well as move constructible. "
	<< L"The receiving Convoy must not hold a value: a held value is never overwritten. "
	<< L"A source Convoy must hold one, and no longer holds it afterwards. "
	<< L"Two Convoys that both hold a value can therefore be swapped, "
	<< L"but a Convoy cannot be assigned to itself. "
	<< L"Copy assignment does not compile, and a const Convoy cannot be assigned to."
	<< h2u::newl
	<< L"The same holds wherever a Convoy is assigned indirectly, such as the move assignment "
	<< L"of a class with a Convoy member or the erasure of a container element. "
	<< L"Whoever assigns has to empty the receiver first, with move." << h2u::newl;

	BEGIN_CODE_BLOCK(move_assignment_ex);
	using h2u::Specimen;

	acp::Convoy<Specimen> cvy = Specimen{ 1 };
	Specimen const first = cvy.move();

	H2U_ASSERT(first == 1 && !cvy.has_value());

	cvy = Specimen{ 2 };

	H2U_ASSERT(*cvy == 2 && *cvy == Specimen::State::MOVE_ASSIGNMENT && cvy.has_value());

	Specimen const second = cvy.move();
	acp::Convoy<Specimen> src = Specimen{ 3 };

	H2U_ASSERT(second == 2 && !cvy.has_value() && src.has_value());

	cvy = std::move(src);

	H2U_ASSERT(
		*cvy == 3 && *cvy == Specimen::State::MOVE_ASSIGNMENT
		&& cvy.has_value() && !src.has_value()
	);

	cvy = cvy.move();

	H2U_ASSERT(*cvy == 3 && cvy.has_value());

	acp::Convoy<Specimen> other = Specimen{ 4 };

	std::swap(cvy, other);

	H2U_ASSERT(*cvy == 4 && *other == 3 && cvy.has_value() && other.has_value());

	struct Holder{
		acp::Convoy<Specimen> member;
	};

	Holder dst{  Specimen{ 5 }  };
	Holder from{  Specimen{ 6 }  };

	(void) dst.member.move();

	dst = std::move(from);

	H2U_ASSERT(*dst.member == 6 && dst.member.has_value() && !from.member.has_value());

	struct Pinned_Holder{
		acp::Convoy<Specimen> const member;
	};

	static_assert(std::is_assignable_v< acp::Convoy<Specimen> &, Specimen && >);
	static_assert(std::is_assignable_v< acp::Convoy<Specimen> &, acp::Convoy<Specimen> && >);
	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> &, Specimen & >);
	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> &, Specimen const & >);
	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> &, acp::Convoy<Specimen> & >);
	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> &, acp::Convoy<Specimen> const && >);
	static_assert(!std::is_assignable_v< acp::Convoy<Specimen> const &, Specimen && >);
	static_assert(std::is_move_assignable_v<Holder>);
	static_assert(!std::is_move_assignable_v<Pinned_Holder>);
	END_CODE_BLOCK_AND_LOAD(move_assignment_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Preconditions(){
	h2u::mdo
	<< h2u::Title(L"Preconditions")
	<< L"operator*, operator->, move, and being the source of a move construction "
	<< L"or a move assignment all require that the Convoy still holds its value. "
	<< L"Receiving a move assignment requires the opposite: the Convoy must not hold a value. "
	<< L"Breaking this stops the program with an assertion in a Debug build."
	<< h2u::newl
	<< L"After its value has left, a Convoy can be asked has_value, which never fails, "
	<< L"be move assigned a new value, or be destroyed."
	<< h2u::empty_line;
}

void inner::Outro(){}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
H2U_HOW2USE_TESTS(acp::test::Test_, Convoy, /**/){
	inner::Intro, inner::Construction, inner::Read_Only_Access, inner::Moving_Out,
	inner::Move_Construction, inner::Move_Assignment, inner::Preconditions, inner::Outro
};
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
