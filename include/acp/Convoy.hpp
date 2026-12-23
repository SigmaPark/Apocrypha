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
	static_assert(std::is_move_constructible_v<T> && std::is_move_assignable_v<T>);

public:
	Convoy(T const &) = delete;

	Convoy(T &&t) noexcept(std::is_nothrow_move_constructible_v<T>)
	: _value( std::move(t) ), _has_value(true){}

	Convoy(Convoy const &) = delete;

	Convoy(Convoy const &&cvy) noexcept(std::is_nothrow_move_constructible_v<T>)
	: _value( std::move(cvy._value) ), _has_value( std::exchange(cvy._has_value, false) ){}

	auto operator=(T const &)->Convoy & = delete;

	auto operator=(T &&t) noexcept(std::is_nothrow_move_assignable_v<T>)->Convoy &{
		_value = std::move(t);
		_has_value = true;

		return *this;
	}

	auto operator=(Convoy const &)->Convoy & = delete;

	auto operator=(Convoy const &&cvy) noexcept(std::is_nothrow_move_assignable_v<T>)->Convoy &{
		_value = std::move(cvy._value);
		_has_value = std::exchange(cvy._has_value, false);

		return *this;
	}

	auto get() const noexcept->T const *{ return _has_value ? std::addressof(_value) : nullptr; }

	auto operator->() const noexcept->T const *{ return std::addressof(**this); }

	auto operator*() const noexcept->T const &{
		assert(_has_value);

		return _value;
	}

	auto has_value() const noexcept->bool{ return _has_value; }

	explicit operator bool() const noexcept{ return has_value(); }

private:
	mutable T _value;
	mutable bool _has_value;
};
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
