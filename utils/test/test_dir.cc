/*************************************************************************
    > File Name: test_dir.cc
    > Author: hsz
    > Brief:
    > Created Time: 2024年11月22日 星期五 15时19分44秒
 ************************************************************************/

#include <string>

#include "catch/catch.hpp"
#include "utils/dir.h"

#if defined(OS_LINUX) || defined(OS_APPLE)
#include <pwd.h>
#include <unistd.h>
#endif

TEST_CASE("test_exists", "[dir]") {
    CHECK(eular::dir::exists("."));
    CHECK(eular::dir::exists("./"));
    CHECK_FALSE(eular::dir::exists(""));
    // Choose a missing child of the existing working directory without relying
    // on a particular temporary-directory path or leaving a file behind.
    std::string missing = "./utils_test_dir_nonexistent";
    while (eular::dir::exists(missing)) {
        missing += "_";
    }
    CHECK_FALSE(eular::dir::exists(missing));
}

TEST_CASE("test_absolute", "[dir]") {
    std::string absPath;

    REQUIRE(eular::dir::absolute("/alpha/./beta/../target", absPath));
    CHECK(absPath == "/alpha/target/");

    absPath.clear();
    REQUIRE(eular::dir::absolute("/alpha/beta/../../..", absPath));
    CHECK(absPath == "/");

    absPath.clear();
    CHECK_FALSE(eular::dir::absolute("", absPath));
    CHECK_FALSE(eular::dir::absolute("relative/path", absPath));

#if defined(OS_WINDOWS)
    // Path normalization is lexical: the drive and directories need not exist.
    absPath.clear();
    REQUIRE(eular::dir::absolute("C:\\alpha\\.\\beta\\..\\target", absPath));
    CHECK(absPath == "C:/alpha/target/");
#else
    const struct passwd* user = getpwuid(getuid());
    REQUIRE(user != nullptr);
    REQUIRE(user->pw_dir != nullptr);
    std::string home = user->pw_dir;
    REQUIRE_FALSE(home.empty());
    while (home.size() > 1 && home.back() == '/') {
        home.pop_back();
    }
    const std::string expected = (home == "/" ? home : home + "/") + "target/";

    absPath.clear();
    REQUIRE(eular::dir::absolute("~/alpha/./beta/../../target", absPath));
    CHECK(absPath == expected);
#endif
}
