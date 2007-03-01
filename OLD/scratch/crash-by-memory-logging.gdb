
This log is indicating, that memory logging might require to use
internally an independent memory management. Like in another case
(exceptions), it might be advisable to use a statically preallocated
pool.

Current directory is /home/christian/Work/dev/systematic/build/gcc32/ITER-7/audit/combopt/event/library/interface/
GNU gdb 2002-04-01-cvs
Copyright 2002 Free Software Foundation, Inc.
GDB is free software, covered by the GNU General Public License, and you are
welcome to change it and/or distribute copies of it under certain conditions.
Type "show copying" to see the conditions.
There is absolutely no warranty for GDB.  Type "show warranty" for details.
This GDB was configured as "i386-linux"...
(gdb) cd /home/christian/Work/dev/systematic/source/combopt/event
/home/christian/Work/dev/systematic/source/combopt/event: No such file or directory.
(gdb) cd /home/christian/Work/dev/systematic/source/combopt/core/event
Working directory /home/christian/Work/dev/systematic/source/combopt/core/event.
(gdb) break 49
Breakpoint 1 at 0x804a4ac: file library/interface/event_queue.t.cpp, line 49.
(gdb) run
Starting program: /var/build/gcc32/ITER-7/audit/combopt/event/library/interface/event_queue.t 
Test Data is taken from: test/test.dat
Results are written to: test/result.log
> run /*
********************************************************************************
Starting run with mask /* and level AUD
--------------------------------------------------------------------------------

Breakpoint 1, combopt::testing::COMPONENT_Event_Queue::test_scratch(diagnostics::unittest::Test_Data&) (data=@0xbffff3a0)
    at library/interface/event_queue.t.cpp:49
(gdb) next

Program received signal SIGSEGV, Segmentation fault.
0x401bb1b7 in memcpy () from /lib/libc.so.6
(gdb) bt
#0  0x401bb1b7 in memcpy () from /lib/libc.so.6
#1  0x4003e850 in std::string& std::string::_M_replace_safe<__gnu_cxx::__normal_iterator<char*, std::string> >(__gnu_cxx::__normal_iterator<char*, std::string>, __gnu_cxx::__normal_iterator<char*, std::string>, __gnu_cxx::__normal_iterator<char*, std::string>, __gnu_cxx::__normal_iterator<char*, std::string>) () from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#2  0x4006532d in std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::operator+<char, std::char_traits<char>, std::allocator<char> >(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) () from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics-ext-mem.so

####### generating the log message -- using strings again --> crash

#3  0x400635eb in diagnostics::memory::Allocation_Database::register_allocation(void*, unsigned) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics-ext-mem.so
#4  0x0804a2f9 in operator new(unsigned) (len=4568)
    at ../../../../build/gcc32/ITER-7/interface/diagnostics/extensions/memory/operators.hpp:13

######## entering diagnostics-ext-mem (from strings)

#5  0x400d8be7 in std::__default_alloc_template<true, 0>::_S_chunk_alloc(unsigned, int&) () from /usr/lib/libstdc++.so.5
#6  0x400d8b08 in std::__default_alloc_template<true, 0>::_S_refill(unsigned) () from /usr/lib/libstdc++.so.5
#7  0x400dbd03 in std::string::_Rep::_S_create(unsigned, std::allocator<char> const&) () from /usr/lib/libstdc++.so.5
#8  0x400dbe58 in std::string::_Rep::_M_clone(std::allocator<char> const&, unsigned) () from /usr/lib/libstdc++.so.5
#9  0x400da25f in std::string::reserve(unsigned) () from /usr/lib/libstdc++.so.5
#10 0x400da632 in std::string::append(char const*, unsigned) () from /usr/lib/libstdc++.so.5
#11 0x400da42a in std::string::append(char const*) () from /usr/lib/libstdc++.so.5
#12 0x0804daba in operator+<char, std::char_traits<char>, std::allocator<char> > (__lhs=@0xbfffee30, 
    __rhs=0x8070660 "combopt::Event_Brooker_Implementation::Event_Brooker_Implementation()")
    at /usr/include/c++/3.2/bits/basic_string.h:954
#13 0x0805c594 in Event_Brooker_Implementation (this=0x807f7e8) at library/interface/event_brooker.cpp:116
#14 0x080528cd in Event_Brooker (this=0xbffff250) at library/interface/event_brooker.cpp:219
#15 0x0804a4b8 in combopt::testing::COMPONENT_Event_Queue::test_scratch(diagnostics::unittest::Test_Data&) (data=@0xbffff3a0)
    at library/interface/event_queue.t.cpp:49
#16 0x0804e19c in diagnostics::unittest::Func_Test_Case<void (*)(diagnostics::unittest::Test_Data&)>::run(diagnostics::unittest::Test_Data&) const (this=0x807f780, test_data=@0xbffff3a0) at ../../../../build/gcc32/ITER-7/interface/diagnostics/unittest/func_test_case.hpp:149
#17 0x40044989 in diagnostics::unittest::Run_Test_Suite_Traversal::visit_hook(diagnostics::unittest::Test_Case const&, std::vector<std::string, std::allocator<std::string> > const&, diagnostics::Level_t) () from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#18 0x40043afa in diagnostics::unittest::Test_Suite_Traversal::traverse(diagnostics::unittest::Test_Suite const&, std::string, std::vector<std::string, std::allocator<std::string> >&, diagnostics::Level_t) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#19 0x40043b58 in diagnostics::unittest::Test_Suite_Traversal::traverse(diagnostics::unittest::Test_Suite const&, std::string, std::vector<std::string, std::allocator<std::string> >&, diagnostics::Level_t) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#20 0x40043b58 in diagnostics::unittest::Test_Suite_Traversal::traverse(diagnostics::unittest::Test_Suite const&, std::string, std::vector<std::string, std::allocator<std::string> >&, diagnostics::Level_t) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#21 0x40043b58 in diagnostics::unittest::Test_Suite_Traversal::traverse(diagnostics::unittest::Test_Suite const&, std::string, std::vector<std::string, std::allocator<std::string> >&, diagnostics::Level_t) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#22 0x400434d6 in diagnostics::unittest::Test_Suite_Traversal::traverse(diagnostics::unittest::Test_Suite const&, std::string const&, diagnostics::Level_t) () from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#23 0x40049d98 in diagnostics::unittest::Local_Test_System_Implementation::run(std::string const&, diagnostics::Level_t, bool) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#24 0x4004b5cc in diagnostics::unittest::Local_Test_System_Implementation::interactive_loop() ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#25 0x4004af61 in diagnostics::unittest::Local_Test_System_Implementation::loop() ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#26 0x400539be in diagnostics::unittest::Local_Test_System_Backend::main(int, char const* const*, int, diagnostics::unittest::Test_Suite*) () from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
#27 0x0804d85d in main (argc=1, argv=0xbffffbe4) at library/interface/event_queue.t.cpp:131
(gdb) fr 18
#18 0x40043afa in diagnostics::unittest::Test_Suite_Traversal::traverse(diagnostics::unittest::Test_Suite const&, std::string, std::vector<std::string, std::allocator<std::string> >&, diagnostics::Level_t) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics.so
(gdb)fr 15
#15 0x0804a4b8 in combopt::testing::COMPONENT_Event_Queue::test_scratch(diagnostics::unittest::Test_Data&) (data=@0xbffff3a0)
    at library/interface/event_queue.t.cpp:49
(gdb) fr 14
#14 0x080528cd in Event_Brooker (this=0xbffff250) at library/interface/event_brooker.cpp:219
(gdb) fr 13
#13 0x0805c594 in Event_Brooker_Implementation (this=0x807f7e8) at library/interface/event_brooker.cpp:116
(gdb) fr 12
#12 0x0804daba in operator+<char, std::char_traits<char>, std::allocator<char> > (__lhs=@0xbfffee30, 
    __rhs=0x8070660 "combopt::Event_Brooker_Implementation::Event_Brooker_Implementation()")
    at /usr/include/c++/3.2/bits/basic_string.h:954
(gdb) fr 11
#11 0x400da42a in std::string::append(char const*) () from /usr/lib/libstdc++.so.5
(gdb) fr 12
#12 0x0804daba in operator+<char, std::char_traits<char>, std::allocator<char> > (__lhs=@0xbfffee30, 
    __rhs=0x8070660 "combopt::Event_Brooker_Implementation::Event_Brooker_Implementation()")
    at /usr/include/c++/3.2/bits/basic_string.h:954
(gdb) fr 13
#13 0x0805c594 in Event_Brooker_Implementation (this=0x807f7e8) at library/interface/event_brooker.cpp:116
(gdb) fr 4
#4  0x0804a2f9 in operator new(unsigned) (len=4568)
    at ../../../../build/gcc32/ITER-7/interface/diagnostics/extensions/memory/operators.hpp:13
(gdb) fr 3
#3  0x400635eb in diagnostics::memory::Allocation_Database::register_allocation(void*, unsigned) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics-ext-mem.so
(gdb) fr 3
#3  0x400635eb in diagnostics::memory::Allocation_Database::register_allocation(void*, unsigned) ()
   from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics-ext-mem.so
(gdb) fr 2
#2  0x4006532d in std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::operator+<char, std::char_traits<char>, std::allocator<char> >(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) () from ../../../../env/../build/gcc32/ITER-7/bin/lib/libdiagnostics-ext-mem.so
(gdb) 