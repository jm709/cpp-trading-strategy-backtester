TEMPLATE = app
CONFIG += console c++17
# QT += core widgets gui  # Commented out for CLI mode - uncomment to re-enable GUI
# QT += testlib

# INCLUDEPATH += $$PWD/googletest/googletest/include
# INCLUDEPATH += $$PWD/googletest/googletest

# SOURCES += \
#     $$PWD/googletest/googletest/src/gtest-all.cc \
#     $$PWD/googletest/googletest/src/gtest_main.cc \
#     tst_config.cpp

SOURCES += \
        backtestConfig.cpp \
        backtestEngine.cpp \
        backtestPortfolio.cpp \
        backtestTransaction.cpp \
        bollingerBandsStrategy.cpp \
        configBuilder.cpp \
        data.cpp \
        indicators.cpp \
        main.cpp \
        # mainwindow.cpp \  # Preserved for future GUI
        smacrossoverstrategy.cpp \
        strategyfactory.cpp \
        trading_strategy.cpp \
        # tst_transaction.cpp

DISTFILES += \
    .gitignore \
    BTC.csv \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_header_macro.h.677179BC2413822C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_max_align_t.h.B8220EF5BA9D1B0C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_null.h.EEDFABA041F0D714.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_nullptr_t.h.C7C5D04D3AB95145.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_offsetof.h.58CB040ABA510397.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_ptrdiff_t.h.6CBBDFC710FB20B0.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_size_t.h.C1CA6364FC108304.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_wchar_t.h.F7BD7701C6494EC2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/__stddef_wint_t.h.594215EF17602404.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_mingw.h.DC6E4837D49CB943.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_mingw_ddk.h.6D771DBE59C9DD3C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_mingw_mac.h.132EDE270412F0D6.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_mingw_off_t.h.4966DDF127D2AA17.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_mingw_secapi.h.2A73AC5100334DA8.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_mingw_stat64.h.617ADE7529285FB0.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/_timeval.h.A153182C6A546535.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/align.h.D629FB1892154A46.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/aligned_buffer.h.FA047AEE8D2A56C5.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/alloc_traits.h.3100A107490A0C59.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/alloc_traits.h.39E8D49443D56D43.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/allocated_ptr.h.F8CCEB98F48912BD.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/allocator.h.3528E95BE433B946.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/assertions.h.B5E137D9CC1E78A7.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/atomic_base.h.81E33B8F552DFA63.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/atomic_lockfree_defines.h.8290691A01F05785.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/atomic_word.h.A3066FD96D148949.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/atomicity.h.DE0A2156D098870E.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/auto_ptr.h.3C8A9B67E3598E8B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/backtestConfig.h.2AF83B2673EDEF14.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/backtestEngine.h.57F8E3012D4D50EB.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/backtestPortfolio.h.A7391984139AB424.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/basic_ios.h.99F782ADB9386884.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/basic_ios.tcc.570309375BCEA1CF.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/basic_string.h.FE2DD9887C1926B0.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/basic_string.tcc.9973823818759A74.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/binders.h.13B1461C83697357.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/bit.9020096EEED18E5F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/c++allocator.h.0C1627E592BE3B52.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/c++config.h.339B6EC7598E45C7.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/c++locale.h.A3AFF2DA1733D48E.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cctype.F4BBFB7F4FB2D116.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cerrno.18DC87B9E2AD3707.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/char_traits.h.8F47DCF9406B05FF.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/charconv.h.AEE5A8180065531A.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/clocale.F1AE24DFD49AC580.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/concept_check.h.15DE0542D29CA6F3.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/concurrence.h.F93C17495033DDA4.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/configBuilder.h.490F0B6FAD3661F2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/corecrt.h.329F34859DFCB9BD.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/corecrt_startup.h.53B8CFE4BCAE9E34.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/corecrt_stdio_config.h.7196444CE7296B11.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/corecrt_wstdlib.h.ED41D2B5DCAF1A93.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cpp_type_traits.h.9538E0FEFF5CB4EB.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cpu_defines.h.831C389AD53C4663.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/crtdefs.h.DEBC4C9E3433B5A2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cstddef.EFD46A9151C49AFC.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cstdio.7BC25B390838B081.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cstdlib.D47EBA22DB37A306.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ctype.h.329CBA12D47A6DFE.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ctype_base.h.B3B06AC4C0794B07.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ctype_inline.h.C325FC50520EC01B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cwchar.80C346A05F820761.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cwctype.A239AD96D030CAA2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cxxabi_forced.h.CF395411A7A6A0D2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/cxxabi_init_exception.h.D9C8EDEDAE0499FF.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/data.h.09072990238E7926.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/debug.h.82C55EA1A0E29118.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/enable_special_members.h.C9527C7D798E01F6.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/erase_if.h.5CE793EF5BF53B07.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/errno.h.1AACF9C1BC0BA500.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/error_constants.h.B8F1E44FE59546CD.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/exception.AB7DF26C7F731713.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/exception.h.E9CB1EE9CE94DB03.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/exception_defines.h.D502913D65DA3F4B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/exception_ptr.h.59AAD25BBCE185B9.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/execution_defs.h.D3AB772ADEAF5AD6.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/functexcept.h.B52CA4A779F10210.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/functional_hash.h.6E68A3610C2D5C51.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/glue_memory_defs.h.EABF017632086945.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/gthr-default.h.5B7C1A11E4ECC266.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/gthr.h.488F2E67B59EA191.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/hash_bytes.h.C1FE96E3102C1380.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/hashtable.h.F790BD1D98CF0C15.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/hashtable_policy.h.D6FD2E2E62C3C194.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/indicators.h.906C2F33DBDCBA43.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/initializer_list.15D6E210A358DB2A.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/invoke.h.E706E6CC6678E66C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ios.E8D28944A590CF09.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ios_base.h.3F7C002A57CC7228.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/iosfwd.5DC15DF68BEBD875.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/iostream.962AB14C99F31890.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/istream.938266671D58E744.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/istream.tcc.BFD904131C9F4733.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/limits.h.B92009119DC766CD.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/limits.h.F76C102ED5A1EE8E.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/locale.h.C4EB9393F94BC68B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/locale_classes.h.A7561B1EE691B42C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/locale_classes.tcc.4E3C2B900839D2EC.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/locale_facets.h.87D343E86F9DF94C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/locale_facets.tcc.2F02E8FD0B2094E9.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/localefwd.h.7FF6A37B56A36B1C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/main.cpp.303AE960546C63F5.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/malloc.h.D78FA8CA98128CCC.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/memory.C62949F332EFCB4F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/memory_resource.h.E6EE7C1B4F9320C2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/memoryfwd.h.5DB637DAC5D33F50.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/mm_malloc.h.F3173B9705D36751.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/move.h.5A8A7761792003E8.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/nested_exception.h.455AFAA6E052D26F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/new.5FE68897D07E063C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/new_allocator.h.EAF379153C0F593B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/node_handle.h.1620D24CF60BDF98.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/numeric_traits.h.DF6C23AF6CEBECBE.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/optional.A6F7CB71AF42399F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/os_defines.h.BBEED96A606F5804.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ostream.6802EB4FAB869699.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ostream.tcc.FCE509D4D00B90FB.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ostream_insert.h.7E8805BCBAAF77FC.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/postypes.h.E5790FDB75F4E22F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/predefined_ops.h.39E163D87374A011.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/process.h.D76E8290E23D56B2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/pstl_config.h.70D987E4D310CA36.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/pthread.h.AD59153453CCAF11.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/pthread_compat.h.4C122923046631D6.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/pthread_signal.h.1A935FF706FF925F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/pthread_time.h.11AE498ED5E2984C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/pthread_unistd.h.955982286DE66490.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/ptr_traits.h.B7655F6777D9A90F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/range_access.h.482E92A81EF1491D.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/refwrap.h.E15A1F05B5F9EECB.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/requires_hosted.h.B5CA194EE81130C4.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/shared_ptr.h.2BA8007FFE117722.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/shared_ptr_atomic.h.963888A9FF9AAF80.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/shared_ptr_base.h.2CE840290B6C81CD.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/signal.h.D5C0C9F311512F72.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/std_abs.h.11E695252809F8AB.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stddef.h.4361ED25CBF08C6D.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdexcept.E9EBE44ED527B5C7.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdint.h.E05A5D1C87F81382.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdint.h.F3EBABFA66223690.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdio.h.6161A73ABAE1B9AD.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdio_s.h.15F0A7538BF42604.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdlib.h.40C242EC6012DF6F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdlib.h.CA318BC42FB4DB5B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stdlib_s.h.E8E9E362084EF8E0.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_algobase.h.16501BAB7C3C763B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_bvector.h.F9CF42BE1FCD50D1.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_construct.h.0537456E4E9EAC88.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_function.h.BD4A274E2BB6518D.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_iterator.h.D8121138DDB2A09A.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_iterator_base_funcs.h.7AF257A036666D0C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_iterator_base_types.h.B2CD24B9A14D2476.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_pair.h.54E759BE20E3C9EA.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_raw_storage_iter.h.5C0E4F724FE46101.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_tempbuf.h.168172B05085D379.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_uninitialized.h.50EF4F1798BEC0EC.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stl_vector.h.EC809BC15CBD0966.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/strategyfactory.h.18544184E30E683F.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/streambuf.6AD10CE34D58A92A.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/streambuf.tcc.7C72E947A1FCA04E.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/streambuf_iterator.h.AE83B0972D304C8C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/string.86286D8BC2B0B7D3.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/string_conversions.h.62B5B055BE3774BE.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/string_view.0593AB001E790B99.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/string_view.tcc.9F494E5CC37E8BB5.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/stringfwd.h.DE1C64705D0FAFE4.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/swprintf.inl.43ED4C7CB00B92B7.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/system_error.CA5848863D10B66C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/time.h.A1B12F65E4B04B1C.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/timeb.h.179B169910652C0E.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/timeb_s.h.D76A2B06B5707D30.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/trading_strategy.h.CB9DF1181D74389B.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/tuple.08DC1F632254D8B7.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/type_traits.AAC5687D10722995.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/type_traits.h.FE12CF02D6AE8D49.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/typeinfo.4B0CDF3356F7DC62.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/types.h.58F5E863204A8B12.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/unique_ptr.h.7B08C27FFC8337B6.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/unordered_map.CB92D5F0F1CFBAF2.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/unordered_map.h.9B8D1F5ABF3EABE4.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/uses_allocator.h.1A4915A1B33C6DAA.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/uses_allocator_args.h.2FBCE512A37BF250.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/utility.h.A204C3AB302CBAC8.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/vadefs.h.A4B722760C35B316.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/vadefs.h.BD581EFB78ADCA3D.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/vector.60C3EF002E47F12E.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/vector.tcc.3CD0D16578A22DB9.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/wchar.h.B0FF1C12568FD85D.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/wchar_s.h.5B5D65DBFE7DAE80.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/.cache/clangd/index/wctype.h.9C40C088E167AD24.idx \
    build/Desktop_Qt_6_9_3_MinGW_64_bit-Debug/.qtc_clangd/compile_commands.json \
    indicatorstempsteal \
    placeholder.txt

HEADERS += \
    backtestConfig.h \
    backtestEngine.h \
    backtestPortfolio.h \
    backtestTransaction.h \
    configBuilder.h \
    data.h \
    indicators.h \
    # mainwindow.h \  # Preserved for future GUI
    strategy_types.h \
    strategyfactory.h \
    trading_strategy.h

# FORMS += \
#     mainwindow.ui  # Preserved for future GUI
