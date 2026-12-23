/*  SPDX-FileCopyrightText: (c) 2026 Jin-Eon Park <greengb@naver.com> <sigma@gm.gist.ac.kr>
*   SPDX-License-Identifier: MIT License
*/
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

#pragma once

#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

namespace acp{
	template<class T>
	class Convoy;
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

template<class T>
class acp::Convoy{
private:
	static_assert(std::is_object_v<T>);
	static_assert(std::is_move_constructible_v<T> && std::is_move_assignable_v<T>);

public:
	Convoy(T const &) = delete;

	Convoy(T &&t) noexcept(std::is_nothrow_move_constructible_v<T>)
	: _value( std::move(t) ), _has_value(true){}

	Convoy(Convoy const &) = delete;

	Convoy(Convoy &&cvy) noexcept(std::is_nothrow_move_constructible_v<T>)
	:
		_value(  ( assert(cvy._has_value), std::move(cvy._value) )  ),
		_has_value( std::exchange(cvy._has_value, false) )
	{}

	auto operator=(T const &)->Convoy & = delete;

	auto operator=(T &&t) noexcept(std::is_nothrow_move_assignable_v<T>)->Convoy &{
		assert(!_has_value);

		if( std::addressof(t) != std::addressof(_value) ){
			_value = std::move(t);
		}

		_has_value = true;

		return *this;
	}

	auto operator=(Convoy const &)->Convoy & = delete;

	auto operator=(Convoy &&cvy) noexcept(std::is_nothrow_move_assignable_v<T>)->Convoy &{
		assert(!_has_value);
		assert(cvy._has_value);

		_value = std::move(cvy._value);
		_has_value = std::exchange(cvy._has_value, false);

		return *this;
	}

	[[nodiscard]] auto move() const noexcept->T &&{
		assert(_has_value);

		_has_value = false;

		return std::move(_value);
	}

	auto operator->() const noexcept->T const *{ return std::addressof(**this); }

	auto operator*() const noexcept->T const &{
		assert(_has_value);

		return _value;
	}

	auto has_value() const noexcept->bool{ return _has_value; }

private:
	mutable T _value;
	mutable bool _has_value;
};
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
