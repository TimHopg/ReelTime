# cmake/CompilerWarnings.cmake
# Shared, strict warning set applied PRIVATE to ReelTime targets.
# Usage: reeltime_set_warnings(<target>)

function(reeltime_set_warnings target)
    set(gcc_clang_warnings
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Woverloaded-virtual
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wimplicit-fallthrough
    )

    set(msvc_warnings
        /W4
        /permissive-
        /w14242 # conversion, possible loss of data
        /w14254 # larger bit field assigned to smaller
        /w14263 # member function does not override
        /w14265 # class has virtual functions but no virtual dtor
        /w14287 # unsigned/negative constant mismatch
        /w14296 # expression is always true/false
        /w14311 # pointer truncation
        /w14545 # expression before comma evaluates to a function
        /w14546 # function call before comma missing argument list
        /w14547 # operator before comma has no effect
        /w14549 # operator before comma has no effect
        /w14555 # expression has no effect
        /w14619 # pragma warning: no warning number
        /w14640 # thread-unsafe static member initialization
        /w14826 # conversion is sign-extended
        /w14905 # wide string literal cast to LPSTR
        /w14906 # string literal cast to LPWSTR
        /w14928 # illegal copy-initialization
    )

    if(MSVC)
        target_compile_options(${target} PRIVATE ${msvc_warnings})
    else()
        target_compile_options(${target} PRIVATE ${gcc_clang_warnings})
    endif()

    if(REELTIME_WARNINGS_AS_ERRORS)
        if(MSVC)
            target_compile_options(${target} PRIVATE /WX)
        else()
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()
