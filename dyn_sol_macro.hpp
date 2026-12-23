/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
*/

#pragma once

#include "dyn_sol_core.hpp"

#if !defined(DYN_SOL_DIRECT)

    #if defined(DYN_SOL_ENABLE) && defined(DYN_SOL_USE_LUAU)

        #define LUA_NUMBER dyn_sol::lua_Number
        #define lua_Number dyn_sol::lua_Number
        #define LUA_INTEGER dyn_sol::lua_Integer
        #define lua_Integer dyn_sol::lua_Integer
        #define lua_Unsigned dyn_sol::lua_Unsigned

        #define lua_CFunction dyn_sol::lua_CFunction
        #define lua_Continuation dyn_sol::lua_Continuation
        #define lua_Destructor dyn_sol::lua_Destructor
        #define lua_Alloc dyn_sol::lua_Alloc
        #define lua_Reader dyn_sol::lua_Reader
        #define lua_Writer dyn_sol::lua_Writer
        #define luaL_Reg dyn_sol::luaL_Reg

        #define lua_newstate dyn_sol::api.lua_newstate
        #define lua_close dyn_sol::api.lua_close
        #define lua_newthread dyn_sol::api.lua_newthread
        #define lua_mainthread dyn_sol::api.lua_mainthread
        #define lua_resetthread dyn_sol::api.lua_resetthread
        #define lua_isthreadreset dyn_sol::api.lua_isthreadreset

        #define lua_absindex dyn_sol::api.lua_absindex
        #define lua_gettop dyn_sol::api.lua_gettop
        #define lua_settop dyn_sol::api.lua_settop
        #define lua_pushvalue dyn_sol::api.lua_pushvalue
        #define lua_remove dyn_sol::api.lua_remove
        #define lua_insert dyn_sol::api.lua_insert
        #define lua_replace dyn_sol::api.lua_replace
        #define lua_checkstack dyn_sol::api.lua_checkstack
        #define lua_xmove dyn_sol::api.lua_xmove

        #define lua_isnumber dyn_sol::api.lua_isnumber
        #define lua_isstring dyn_sol::api.lua_isstring
        #define lua_iscfunction dyn_sol::api.lua_iscfunction
        #define lua_isuserdata dyn_sol::api.lua_isuserdata
        #define lua_type dyn_sol::api.lua_type
        #define lua_typename dyn_sol::api.lua_typename
        #define lua_equal dyn_sol::api.lua_equal
        #define lua_rawequal dyn_sol::api.lua_rawequal
        #define lua_lessthan dyn_sol::api.lua_lessthan

        #define lua_tonumberx dyn_sol::api.lua_tonumberx
        #define lua_tointegerx dyn_sol::api.lua_tointegerx
        #define lua_tounsignedx dyn_sol::api.lua_tounsignedx
        #define lua_objlen dyn_sol::api.lua_objlen
        #define lua_toboolean dyn_sol::api.lua_toboolean
        #define lua_tolstring dyn_sol::api.lua_tolstring
        #define lua_tocfunction dyn_sol::api.lua_tocfunction
        #define lua_touserdata dyn_sol::api.lua_touserdata
        #define lua_touserdatatagged dyn_sol::api.lua_touserdatatagged
        #define lua_tolightuserdatatagged dyn_sol::api.lua_tolightuserdatatagged
        #define lua_userdatatag dyn_sol::api.lua_userdatatag
        #define lua_tothread dyn_sol::api.lua_tothread
        #define lua_topointer dyn_sol::api.lua_topointer
        #define lua_tovector dyn_sol::api.lua_tovector
        #define lua_tobuffer dyn_sol::api.lua_tobuffer

        #define lua_pushnil dyn_sol::api.lua_pushnil
        #define lua_pushnumber dyn_sol::api.lua_pushnumber
        #define lua_pushinteger dyn_sol::api.lua_pushinteger
        #define lua_pushunsigned dyn_sol::api.lua_pushunsigned
        #define lua_pushlstring dyn_sol::api.lua_pushlstring
        #define lua_pushstring dyn_sol::api.lua_pushstring
        #define lua_pushvfstring dyn_sol::api.lua_pushvfstring
        #define lua_pushfstringL dyn_sol::api.lua_pushfstringL
        #define lua_pushcclosurek dyn_sol::api.lua_pushcclosurek
        #define lua_pushboolean dyn_sol::api.lua_pushboolean
        #define lua_pushthread dyn_sol::api.lua_pushthread
        #define lua_pushlightuserdatatagged dyn_sol::api.lua_pushlightuserdatatagged
        #define lua_pushvector dyn_sol::api.lua_pushvector
        #define lua_newuserdatatagged dyn_sol::api.lua_newuserdatatagged
        #define lua_newuserdatadtor dyn_sol::api.lua_newuserdatadtor
        #define lua_newbuffer dyn_sol::api.lua_newbuffer

        #define lua_gettable dyn_sol::api.lua_gettable
        #define lua_getfield dyn_sol::api.lua_getfield
        #define lua_rawgetfield dyn_sol::api.lua_rawgetfield
        #define lua_rawget dyn_sol::api.lua_rawget
        #define lua_rawgeti dyn_sol::api.lua_rawgeti
        #define lua_rawgetptagged dyn_sol::api.lua_rawgetptagged
        #define lua_createtable dyn_sol::api.lua_createtable
        #define lua_getmetatable dyn_sol::api.lua_getmetatable
        #define lua_getfenv dyn_sol::api.lua_getfenv

        #define lua_settable dyn_sol::api.lua_settable
        #define lua_setfield dyn_sol::api.lua_setfield
        #define lua_rawsetfield dyn_sol::api.lua_rawsetfield
        #define lua_rawset dyn_sol::api.lua_rawset
        #define lua_rawseti dyn_sol::api.lua_rawseti
        #define lua_rawsetptagged dyn_sol::api.lua_rawsetptagged
        #define lua_setmetatable dyn_sol::api.lua_setmetatable
        #define lua_setfenv dyn_sol::api.lua_setfenv

        #define lua_call dyn_sol::api.lua_call
        #define lua_pcall dyn_sol::api.lua_pcall
        #define lua_cpcall dyn_sol::api.lua_cpcall
        #define lua_callyieldable dyn_sol::api.lua_callyieldable
        #define lua_pcallyieldable dyn_sol::api.lua_pcallyieldable
        #define luau_load dyn_sol::api.luau_load
        #define luau_loadlazy dyn_sol::api.luau_loadlazy
        #define luau_compile dyn_sol::api.luau_compile

        #define lua_yield dyn_sol::api.lua_yield
        #define lua_resume dyn_sol::api.lua_resume
        #define lua_status dyn_sol::api.lua_status
        #define lua_isyieldable dyn_sol::api.lua_isyieldable
        #define lua_costatus dyn_sol::api.lua_costatus

        #define lua_gc dyn_sol::api.lua_gc

        #define lua_error dyn_sol::api.lua_error
        #define lua_next dyn_sol::api.lua_next
        #define lua_concat dyn_sol::api.lua_concat
        #define lua_getallocf dyn_sol::api.lua_getallocf
        #define lua_setuserdatadtor dyn_sol::api.lua_setuserdatadtor
        #define lua_getuserdatadtor dyn_sol::api.lua_getuserdatadtor
        #define lua_setuserdatatag dyn_sol::api.lua_setuserdatatag
        #define lua_ref dyn_sol::api.lua_ref
        #define lua_unref dyn_sol::api.lua_unref
        #define lua_callbacks dyn_sol::api.lua_callbacks

        #define luaopen_base dyn_sol::api.luaopen_base
        #define luaopen_coroutine dyn_sol::api.luaopen_coroutine
        #define luaopen_table dyn_sol::api.luaopen_table
        #define luaopen_os dyn_sol::api.luaopen_os
        #define luaopen_string dyn_sol::api.luaopen_string
        #define luaopen_bit32 dyn_sol::api.luaopen_bit32
        #define luaopen_buffer dyn_sol::api.luaopen_buffer
        #define luaopen_utf8 dyn_sol::api.luaopen_utf8
        #define luaopen_class dyn_sol::api.luaopen_class
        #define luaopen_math dyn_sol::api.luaopen_math
        #define luaopen_debug dyn_sol::api.luaopen_debug
        #define luaopen_vector dyn_sol::api.luaopen_vector
        #define luaopen_integer dyn_sol::api.luaopen_integer
        #define luaL_openlibs dyn_sol::api.luaL_openlibs
        #define luaL_sandbox dyn_sol::api.luaL_sandbox
        #define luaL_sandboxthread dyn_sol::api.luaL_sandboxthread

        #define luaL_newstate dyn_sol::api.luaL_newstate
        #define luaL_register dyn_sol::api.luaL_register
        #define luaL_getmetafield dyn_sol::api.luaL_getmetafield
        #define luaL_callmeta dyn_sol::api.luaL_callmeta
        #define luaL_typeerrorL dyn_sol::api.luaL_typeerrorL
        #define luaL_argerrorL dyn_sol::api.luaL_argerrorL
        #define luaL_errorL dyn_sol::api.luaL_errorL
        #define luaL_checklstring dyn_sol::api.luaL_checklstring
        #define luaL_optlstring dyn_sol::api.luaL_optlstring
        #define luaL_checknumber dyn_sol::api.luaL_checknumber
        #define luaL_optnumber dyn_sol::api.luaL_optnumber
        #define luaL_checkinteger dyn_sol::api.luaL_checkinteger
        #define luaL_optinteger dyn_sol::api.luaL_optinteger
        #define luaL_checkstack dyn_sol::api.luaL_checkstack
        #define luaL_checktype dyn_sol::api.luaL_checktype
        #define luaL_checkany dyn_sol::api.luaL_checkany
        #define luaL_newmetatable dyn_sol::api.luaL_newmetatable
        #define luaL_checkudata dyn_sol::api.luaL_checkudata
        #define luaL_where dyn_sol::api.luaL_where
        #define luaL_checkoption dyn_sol::api.luaL_checkoption
        #define luaL_tolstring dyn_sol::api.luaL_tolstring
        #define luaL_findtable dyn_sol::api.luaL_findtable
        #define luaL_traceback dyn_sol::api.luaL_traceback
        #define luaL_buffinit dyn_sol::api.luaL_buffinit
        #define luaL_prepbuffsize dyn_sol::api.luaL_prepbuffsize
        #define luaL_addlstring dyn_sol::api.luaL_addlstring
        #define luaL_addvalue dyn_sol::api.luaL_addvalue
        #define luaL_pushresult dyn_sol::api.luaL_pushresult
        #define luaL_pushresultsize dyn_sol::api.luaL_pushresultsize
        #define luaL_buffinitsize dyn_sol::api.luaL_buffinitsize
        #define luaL_ref dyn_sol::api.luaL_ref
        #define luaL_unref dyn_sol::api.luaL_unref
        #define luaL_loadstring dyn_sol::api.luaL_loadstring
        #define luaL_loadbuffer dyn_sol::api.luaL_loadbuffer
        #define luaL_loadbufferx dyn_sol::api.luaL_loadbufferx

        #define lua_getinfo dyn_sol::api.lua_getinfo
        #define lua_getupvalue dyn_sol::api.lua_getupvalue
        #define lua_setupvalue dyn_sol::api.lua_setupvalue

    #elif defined(DYN_SOL_ENABLE)

        #define LUA_NUMBER dyn_sol::lua_Number
        #define lua_Number dyn_sol::lua_Number
        #define LUA_INTEGER dyn_sol::lua_Integer
        #define lua_Integer dyn_sol::lua_Integer

        #define lua_CFunction dyn_sol::lua_CFunction
        #define lua_Writer dyn_sol::lua_Writer
        #define lua_Reader dyn_sol::lua_Reader
        #define lua_Alloc dyn_sol::lua_Alloc
        #define luaL_Reg dyn_sol::luaL_Reg

        // State-management
        #define lua_newstate dyn_sol::api.lua_newstate
        #define lua_close dyn_sol::api.lua_close
        #define lua_newthread dyn_sol::api.lua_newthread
        #define lua_atpanic dyn_sol::api.lua_atpanic

        // Basic stack manipulation
        #define lua_gettop dyn_sol::api.lua_gettop
        #define lua_settop dyn_sol::api.lua_settop
        #define lua_pushvalue dyn_sol::api.lua_pushvalue
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_remove dyn_sol::api.lua_remove
            #define lua_insert dyn_sol::api.lua_insert
            #define lua_replace dyn_sol::api.lua_replace
        #else
            #define lua_absindex dyn_sol::api.lua_absindex
        #endif
        #define lua_checkstack dyn_sol::api.lua_checkstack
        #define lua_xmove dyn_sol::api.lua_xmove
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
            #define lua_rotate dyn_sol::api.lua_rotate
        #endif

        // Type / predicate helpers
        #define lua_isnumber dyn_sol::api.lua_isnumber
        #define lua_isstring dyn_sol::api.lua_isstring
        #define lua_iscfunction dyn_sol::api.lua_iscfunction
        #define lua_isuserdata dyn_sol::api.lua_isuserdata
        #define lua_type dyn_sol::api.lua_type
        #define lua_typename dyn_sol::api.lua_typename
        #if !defined(DYN_SOL_USE_LUA54)
            #define lua_equal dyn_sol::api.lua_equal
            #define lua_lessthan dyn_sol::api.lua_lessthan
        #endif
        #define lua_rawequal dyn_sol::api.lua_rawequal

        // Conversions (stack to C)
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_tonumber dyn_sol::api.lua_tonumber
            #define lua_tointeger dyn_sol::api.lua_tointeger
            #define lua_objlen dyn_sol::api.lua_objlen
        #else
            #define lua_tonumberx dyn_sol::api.lua_tonumberx
            #define lua_tointegerx dyn_sol::api.lua_tointegerx
            #define lua_rawlen dyn_sol::api.lua_rawlen
        #endif
        #define lua_toboolean dyn_sol::api.lua_toboolean
        #define lua_tolstring dyn_sol::api.lua_tolstring
        #define lua_tocfunction dyn_sol::api.lua_tocfunction
        #define lua_touserdata dyn_sol::api.lua_touserdata
        #define lua_tothread dyn_sol::api.lua_tothread
        #define lua_topointer dyn_sol::api.lua_topointer

        // Push functions (C to stack)
        #define lua_pushnil dyn_sol::api.lua_pushnil
        #define lua_pushnumber dyn_sol::api.lua_pushnumber
        #define lua_pushinteger dyn_sol::api.lua_pushinteger
        #define lua_pushlstring dyn_sol::api.lua_pushlstring
        #define lua_pushstring dyn_sol::api.lua_pushstring
        #define lua_pushvfstring dyn_sol::api.lua_pushvfstring
        #define lua_pushfstring dyn_sol::api.lua_pushfstring
        #define lua_pushcclosure dyn_sol::api.lua_pushcclosure
        #define lua_pushboolean dyn_sol::api.lua_pushboolean
        #define lua_pushlightuserdata dyn_sol::api.lua_pushlightuserdata
        #define lua_pushthread dyn_sol::api.lua_pushthread

        // Get functions (Lua to stack)
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_getglobal(L, s) lua_getfield(L, LUA_GLOBALSINDEX, s)
        #else
            #define lua_getglobal dyn_sol::api.lua_getglobal
        #endif
        #define lua_gettable dyn_sol::api.lua_gettable
        #define lua_getfield dyn_sol::api.lua_getfield
        #define lua_rawget dyn_sol::api.lua_rawget
        #define lua_rawgeti dyn_sol::api.lua_rawgeti
        #define lua_createtable dyn_sol::api.lua_createtable
        #if defined(DYN_SOL_USE_LUA54)
            #define lua_newuserdatauv dyn_sol::api.lua_newuserdatauv
        #else
            #define lua_newuserdata dyn_sol::api.lua_newuserdata
        #endif
        #define lua_getmetatable dyn_sol::api.lua_getmetatable
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_getfenv dyn_sol::api.lua_getfenv
        #endif

        // Set functions (stack to Lua)
        #define lua_settable dyn_sol::api.lua_settable
        #define lua_setfield dyn_sol::api.lua_setfield
        #define lua_rawset dyn_sol::api.lua_rawset
        #define lua_rawseti dyn_sol::api.lua_rawseti
        #define lua_setmetatable dyn_sol::api.lua_setmetatable
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_setfenv dyn_sol::api.lua_setfenv
            #define lua_setglobal(L, s) lua_setfield(L, LUA_GLOBALSINDEX, s)
        #else
            #define lua_setglobal dyn_sol::api.lua_setglobal
        #endif

        // Call / protected call
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_call dyn_sol::api.lua_call
            #define lua_pcall dyn_sol::api.lua_pcall
            #define lua_cpcall dyn_sol::api.lua_cpcall
        #else
            #define lua_callk dyn_sol::api.lua_callk
            #define lua_pcallk dyn_sol::api.lua_pcallk
        #endif
        #define lua_load dyn_sol::api.lua_load
        #define lua_dump dyn_sol::api.lua_dump

        // Coroutine helpers
        #define lua_isyieldable dyn_sol::api.lua_isyieldable
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define lua_yield dyn_sol::api.lua_yield
        #else
            #define lua_yieldk dyn_sol::api.lua_yieldk
        #endif
        #define lua_resume dyn_sol::api.lua_resume
        #define lua_status dyn_sol::api.lua_status

        // Garbage collector
        #define lua_gc dyn_sol::api.lua_gc

        // Miscellaneous
        #define lua_error dyn_sol::api.lua_error
        #define lua_next dyn_sol::api.lua_next
        #define lua_concat dyn_sol::api.lua_concat
        #define lua_getallocf dyn_sol::api.lua_getallocf
        #define lua_setallocf dyn_sol::api.lua_setallocf

        // Libraries
        #define luaopen_base dyn_sol::api.luaopen_base
        #define luaopen_table dyn_sol::api.luaopen_table
        #define luaopen_io dyn_sol::api.luaopen_io
        #define luaopen_os dyn_sol::api.luaopen_os
        #define luaopen_string dyn_sol::api.luaopen_string
        #define luaopen_math dyn_sol::api.luaopen_math
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define luaopen_bit dyn_sol::api.luaopen_bit
        #endif
        #define luaopen_debug dyn_sol::api.luaopen_debug
        #define luaopen_package dyn_sol::api.luaopen_package
        #if defined(DYN_SOL_USE_LUA55)
            #ifdef luaL_openlibs
                #undef luaL_openlibs
            #endif
            #define luaL_openselectedlibs dyn_sol::api.luaL_openselectedlibs
            #define luaL_openlibs(L) dyn_sol::api.luaL_openselectedlibs((L), ~0, 0)
        #else
            #define luaL_openlibs dyn_sol::api.luaL_openlibs
        #endif

        // Lua auxiliary library (lauxlib.h)
        #define luaL_newstate dyn_sol::api.luaL_newstate
        #if !defined(DYN_SOL_USE_LUA54)
            #define luaL_openlib dyn_sol::api.luaL_openlib
        #endif
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define luaL_register dyn_sol::api.luaL_register
            #define luaL_typerror dyn_sol::api.luaL_typerror
        #endif
        #define luaL_getmetafield dyn_sol::api.luaL_getmetafield
        #define luaL_callmeta dyn_sol::api.luaL_callmeta
        #define luaL_argerror dyn_sol::api.luaL_argerror
        #define luaL_checklstring dyn_sol::api.luaL_checklstring
        #define luaL_optlstring dyn_sol::api.luaL_optlstring
        #define luaL_checknumber dyn_sol::api.luaL_checknumber
        #define luaL_optnumber dyn_sol::api.luaL_optnumber
        #define luaL_checkinteger dyn_sol::api.luaL_checkinteger
        #define luaL_optinteger dyn_sol::api.luaL_optinteger
        #define luaL_checkstack dyn_sol::api.luaL_checkstack
        #define luaL_checktype dyn_sol::api.luaL_checktype
        #define luaL_checkany dyn_sol::api.luaL_checkany
        #define luaL_newmetatable dyn_sol::api.luaL_newmetatable
        #define luaL_checkudata dyn_sol::api.luaL_checkudata
        #define luaL_where dyn_sol::api.luaL_where
        #define luaL_error dyn_sol::api.luaL_error
        #define luaL_checkoption dyn_sol::api.luaL_checkoption
        #define luaL_ref dyn_sol::api.luaL_ref
        #define luaL_unref dyn_sol::api.luaL_unref
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
            #define luaL_loadfile dyn_sol::api.luaL_loadfile
            #define luaL_loadbuffer dyn_sol::api.luaL_loadbuffer
            #define luaL_findtable dyn_sol::api.luaL_findtable
            #define luaL_prepbuffer dyn_sol::api.luaL_prepbuffer
        #else
            #define luaL_loadbufferx dyn_sol::api.luaL_loadbufferx
        #endif
        #define luaL_loadstring dyn_sol::api.luaL_loadstring
        #define luaL_gsub dyn_sol::api.luaL_gsub
        #define luaL_buffinit dyn_sol::api.luaL_buffinit
        #define luaL_addlstring dyn_sol::api.luaL_addlstring
        #define luaL_addstring dyn_sol::api.luaL_addstring
        #define luaL_addvalue dyn_sol::api.luaL_addvalue
        #define luaL_pushresult dyn_sol::api.luaL_pushresult

        // 5.2+ stack helpers
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
            #define lua_compare dyn_sol::api.lua_compare
            #define lua_len dyn_sol::api.lua_len
            #define lua_rawgetp dyn_sol::api.lua_rawgetp
            #define lua_rawsetp dyn_sol::api.lua_rawsetp
            #define lua_arith dyn_sol::api.lua_arith
            #define lua_version dyn_sol::api.lua_version
        #endif

        // 5.3+ integer and numeric-index helpers
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
            #define lua_copy dyn_sol::api.lua_copy
            #define lua_geti dyn_sol::api.lua_geti
            #define lua_seti dyn_sol::api.lua_seti
            #define lua_isinteger dyn_sol::api.lua_isinteger
        #endif

        // User values
        #if defined(DYN_SOL_USE_LUA52)
            #define lua_getuservalue dyn_sol::api.lua_getuservalue
            #define lua_setuservalue dyn_sol::api.lua_setuservalue
        #elif defined(DYN_SOL_USE_LUA53)
            #define lua_getuservalue dyn_sol::api.lua_getuservalue
            #define lua_setuservalue dyn_sol::api.lua_setuservalue
        #elif defined(DYN_SOL_USE_LUA54)
            #define lua_getiuservalue dyn_sol::api.lua_getiuservalue
            #define lua_setiuservalue dyn_sol::api.lua_setiuservalue
        #endif

        // Debug / introspection
        #define lua_getstack dyn_sol::api.lua_getstack
        #define lua_getinfo dyn_sol::api.lua_getinfo
        #define lua_getupvalue dyn_sol::api.lua_getupvalue
        #define lua_setupvalue dyn_sol::api.lua_setupvalue

        // 5.2+ auxiliary-library helpers
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
            #define luaL_setfuncs dyn_sol::api.luaL_setfuncs
            #define luaL_requiref dyn_sol::api.luaL_requiref
            #define luaL_len dyn_sol::api.luaL_len
            #define luaL_tolstring dyn_sol::api.luaL_tolstring
            #define luaL_setmetatable dyn_sol::api.luaL_setmetatable
            #define luaL_testudata dyn_sol::api.luaL_testudata
            #define luaL_loadfilex dyn_sol::api.luaL_loadfilex
            #define luaL_getsubtable dyn_sol::api.luaL_getsubtable
            #define luaL_traceback dyn_sol::api.luaL_traceback
            #define luaL_prepbuffsize dyn_sol::api.luaL_prepbuffsize
            #define luaL_pushresultsize dyn_sol::api.luaL_pushresultsize
            #define luaL_buffinitsize dyn_sol::api.luaL_buffinitsize
            #define lua_stringtonumber dyn_sol::api.lua_stringtonumber
            #define luaL_checkversion_ dyn_sol::api.luaL_checkversion_
        #endif

        // LuaJIT
        #if defined(DYN_SOL_USE_LUAJIT)
            #define luaopen_ffi dyn_sol::api.luaopen_ffi
            #define luaopen_jit dyn_sol::api.luaopen_jit
            #define luaJIT_setmode dyn_sol::api.luaJIT_setmode
            #define luaJIT_profile_start dyn_sol::api.luaJIT_profile_start
            #define luaJIT_profile_stop dyn_sol::api.luaJIT_profile_stop
            #define luaJIT_profile_dumpstack dyn_sol::api.luaJIT_profile_dumpstack
        #endif

    #endif

#endif
