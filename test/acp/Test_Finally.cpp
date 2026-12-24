#include "Test_Finally.hpp"
#include "acp/Finally.hpp"
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace{
	namespace inner{
		void Intro();
		void Behavior();
		void Forwarding();
		void Cancel();
		void Types();
		void Notes();
		void Outro();
	}
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

void inner::Intro(){
	h2u::mdo
	<< h2u::Title(L"Introduction")
	<< L"acp::Finally creates a non-copyable and non-movable scope guard. "
	<< L"It borrows lvalues and owns rvalues, then invokes the action at scope exit. "
	<< L"cancel prevents that action from running."
	<< h2u::empty_line;
}

void inner::Behavior(){
	h2u::mdo
	<< h2u::Title(L"Scope Exit")
	<< L"Actions run once at scope exit, in reverse declaration order. "
	<< L"They also run while an exception unwinds the stack." << h2u::newl;

	BEGIN_CODE_BLOCK(behavior_ex);
	std::vector<int> order;

	{
		auto const first = acp::Finally( [&]{ order.push_back(1); } );
		auto const second = acp::Finally( [&]{ order.push_back(2); } );
	}

	H2U_ASSERT(order[0] == 2 && order[1] == 1);

	try{
		auto const guard = acp::Finally( [&]{ order.push_back(3); } );

		throw std::runtime_error("leave scope");
	}
	catch(std::runtime_error const &){
	}

	H2U_ASSERT(order[2] == 3);
	END_CODE_BLOCK_AND_LOAD(behavior_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Forwarding(){
	h2u::mdo
	<< h2u::Title(L"Value Categories")
	<< L"An lvalue argument is borrowed, so a later change is visible. "
	<< L"An rvalue argument is owned and is passed as an rvalue. "
	<< L"The callable follows the same rule, selecting operator() & or operator() &&."
	<< h2u::newl;

	BEGIN_CODE_BLOCK(forwarding_ex);

	struct Lvalue_callable{
		int *result;
		void operator()(int value) &{ *result = value; }
	};

	struct Rvalue_callable{
		int *result;
		void operator()(int value) &&{ *result = value; }
	};

	int borrowed = 1;
	int result = 0;
	Lvalue_callable lvalue{ &result };

	{
		auto const guard = acp::Finally(lvalue, borrowed);
		borrowed = 2;
	}

	H2U_ASSERT(result == 2);
	result = 0;

	{
		auto const guard = acp::Finally(Rvalue_callable{ &result }, 3);
	}

	H2U_ASSERT(result == 3);

	using h2u::Specimen;
	Specimen source{ 4 };
	bool moved = false;

	{
		auto const guard = acp::Finally
		(
			[&](Specimen &&specimen){
				Specimen const result = std::move(specimen);
				moved = result == 4 && result == Specimen::State::MOVE_CONSTRUCTION;
			},
			std::move(source)
		);
	}

	H2U_ASSERT(moved);

	struct Move_only{
		std::unique_ptr<int> value;
		Move_only(int v) : value( std::make_unique<int>(v) ){}
		Move_only(Move_only const &) = delete;
		Move_only(Move_only &&) = default;
	};

	int move_only_result = 0;

	{
		auto const guard = acp::Finally
		(
			[&](Move_only &&object){ move_only_result = *object.value; },
			Move_only{ 5 }
		);
	}

	H2U_ASSERT(move_only_result == 5);
	END_CODE_BLOCK_AND_LOAD(forwarding_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Cancel(){
	h2u::mdo
	<< h2u::Title(L"Cancel")
	<< L"cancel is non-const, so a const guard cannot be cancelled. "
	<< L"Calling it twice is harmless and prevents the action." << h2u::newl;

	BEGIN_CODE_BLOCK(cancel_ex);
	int count = 0;

	{
		auto guard = acp::Finally([&]{ ++count; });
		guard.cancel();
		guard.cancel();
	}

	H2U_ASSERT(count == 0);

	struct B{};

	struct F{
		void operator()(int, B) const{}
	};

	F f;
	int a = 0;

	using Guard = decltype( acp::Finally(f, a, B{}) );
	using Expected = acp::Final_guard<F &, int &, B>;
	using Cancel = decltype(&Guard::cancel);
	static_assert(std::is_same_v<Guard, Expected>);
	static_assert(!std::is_invocable_v<Cancel, Guard const &>);
	END_CODE_BLOCK_AND_LOAD(cancel_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Types(){
	h2u::mdo
	<< h2u::Title(L"Interface")
	<< L"Finally uses std::invoke semantics, so member function pointers work. "
	<< L"The four special members are deleted, and C++17 copy elision returns the guard."
	<< h2u::newl;

	BEGIN_CODE_BLOCK(types_ex);

	struct Receiver{
		void add(int value){ total += value; }
		int total = 0;
	};

	Receiver receiver;

	{
		auto const guard = acp::Finally
		(
			&Receiver::add,
			receiver,
			7
		);
	}

	H2U_ASSERT(receiver.total == 7);

	struct Callable{
		void operator()(int) const{}
	};

	Callable callable;
	using F = decltype( acp::Finally(callable, 1) );

	static_assert(!std::is_copy_constructible_v<F>);
	static_assert(!std::is_move_constructible_v<F>);
	static_assert(!std::is_copy_assignable_v<F>);
	static_assert(!std::is_move_assignable_v<F>);
	END_CODE_BLOCK_AND_LOAD(types_ex);

	h2u::mdo << h2u::empty_line;
}

void inner::Notes(){
	h2u::mdo
	<< h2u::Title(L"Notes")
	<< L"Finally is nodiscard, so discarding it should warn. "
	<< L"Its destructor is noexcept: an action that throws terminates. "
	<< L"If construction throws, the guard is never alive and the action does not run."
	<< h2u::empty_line;
}

void inner::Outro(){}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
H2U_HOW2USE_TESTS(acp::test::Test_, Finally, /**/){
	inner::Intro, inner::Behavior, inner::Forwarding, inner::Cancel,
	inner::Types, inner::Notes, inner::Outro
};
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
