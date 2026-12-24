/*  SPDX-FileCopyrightText: (c) 2026 Jin-Eon Park <greengb@naver.com> <sigma@gm.gist.ac.kr>
*   SPDX-License-Identifier: MIT License
*/
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

namespace acp{
	template<class FN, class...ARGS>
	class[[nodiscard]] Final_guard;

	namespace _detail{
		template<class FN, class...ARGS>
		inline bool constexpr  
			is_Nxct_final_guard_v
			= std::is_nothrow_constructible_v<FN, FN &&>
			&& std::is_nothrow_constructible_v< std::tuple<ARGS...>, ARGS &&... >
		;
	}

	template<class FN, class...ARGS>
	[[nodiscard]] auto Finally(FN &&fn, ARGS &&...args)
	noexcept(_detail::is_Nxct_final_guard_v<FN, ARGS...>)->Final_guard<FN, ARGS...>;
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

template<class FN, class...ARGS>
class acp::Final_guard{
private:
	template<class FN_, class...ARGS_>
	friend auto acp::Finally(FN_ &&fn, ARGS_ &&...args)
	noexcept(_detail::is_Nxct_final_guard_v<FN_, ARGS_...>)->Final_guard<FN_, ARGS_...>;

	Final_guard(FN &&fn, ARGS &&...args) noexcept(_detail::is_Nxct_final_guard_v<FN, ARGS...>)
	: _fn( std::forward<FN>(fn) ), _args( std::forward<ARGS>(args)... ), _cancelled(false){}

public:
	static_assert(std::is_invocable_v<FN, ARGS...>);
	static_assert( !std::is_rvalue_reference_v<FN> && (!std::is_rvalue_reference_v<ARGS> && ...) );

	Final_guard(Final_guard const &) = delete;
	auto operator=(Final_guard const &)->Final_guard & = delete;

	~Final_guard() noexcept{
		if(!_cancelled){
			std::apply( std::forward<FN>(_fn), std::move(_args) );
		}
	}

	void cancel() noexcept{ _cancelled = true; }

private:
	FN _fn;
	std::tuple<ARGS...> _args;
	bool _cancelled;
};
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$

template<class FN, class...ARGS>
auto acp::Finally(FN &&fn, ARGS &&...args) noexcept(_detail::is_Nxct_final_guard_v<FN, ARGS...>)
->Final_guard<FN, ARGS...>{
	return{ std::forward<FN>(fn), std::forward<ARGS>(args)... };
}
//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$//--//--//--//--//-$
