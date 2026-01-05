#include <catch2/catch_test_macros.hpp>
#include <string>
#include "html_parse.hpp"

TEST_CASE("HTML parsing works on real API output", "[html_parse]"){
    SECTION( "normal output" ) {
        // from https://www.csauthors.net/services/path/a/b
        std::string data = R"({"html":"<div class=\"coauthor\">\n  <strong>\n    <a href=\"/-anau-mesui/\">'Anau Mesui</a>\n  </strong>\n</div>\n<a id=\"showdetails\" class=\"details\">\n  <i class=\"fa fa-plus-circle\"></i>\n  <i>details</i>\n</a>\n<div id=\"details\" style=\"display:none\">\n  <div class=\"coauthors\">\n    <div class=\"publications\">\n      co-authored\n      <a onclick=\"getCommonPapers({&quot;value&quot;:&quot;'Anau Mesui&quot;,&quot;url&quot;:&quot;-anau-mesui/&quot;},{&quot;value&quot;:&quot;Lena Waizenegger&quot;,&quot;url&quot;:&quot;lena-waizenegger/&quot;},1)\">1 paper</a>\n      with\n    </div>\n  </div>\n  <div class=\"coauthors\">\n    <a href=\"/lena-waizenegger/\">Lena Waizenegger</a>\n    <div class=\"publications\">\n      co-authored\n      <a onclick=\"getCommonPapers({&quot;value&quot;:&quot;Lena Waizenegger&quot;,&quot;url&quot;:&quot;lena-waizenegger/&quot;},{&quot;value&quot;:&quot;Stephen C. Wingreen&quot;,&quot;url&quot;:&quot;stephen-c-wingreen/&quot;},1)\">1 paper</a>\n      with\n    </div>\n  </div>\n  <div class=\"coauthors\">\n    <a href=\"/stephen-c-wingreen/\">Stephen C. Wingreen</a>\n    <div class=\"publications\">\n      co-authored\n      <a onclick=\"getCommonPapers({&quot;value&quot;:&quot;Stephen C. Wingreen&quot;,&quot;url&quot;:&quot;stephen-c-wingreen/&quot;},{&quot;value&quot;:&quot;Kim-Kwang Raymond Choo&quot;,&quot;url&quot;:&quot;kim-kwang-raymond-choo/&quot;},1)\">1 paper</a>\n      with\n    </div>\n  </div>\n  <div class=\"coauthors\">\n    <a href=\"/kim-kwang-raymond-choo/\">Kim-Kwang Raymond Choo</a>\n    <div class=\"publications\">\n      co-authored\n      <a onclick=\"getCommonPapers({&quot;value&quot;:&quot;Kim-Kwang Raymond Choo&quot;,&quot;url&quot;:&quot;kim-kwang-raymond-choo/&quot;},{&quot;value&quot;:&quot;Joel J. P. C. Rodrigues&quot;,&quot;url&quot;:&quot;joel-j-p-c-rodrigues/&quot;},8)\">8 papers</a>\n      with\n    </div>\n  </div>\n  <div class=\"coauthors\">\n    <a href=\"/joel-j-p-c-rodrigues/\">Joel J. P. C. Rodrigues</a>\n    <div class=\"publications\">\n      co-authored\n      <a onclick=\"getCommonPapers({&quot;value&quot;:&quot;Joel J. P. C. Rodrigues&quot;,&quot;url&quot;:&quot;joel-j-p-c-rodrigues/&quot;},{&quot;value&quot;:&quot;Stefan C. Kremer&quot;,&quot;url&quot;:&quot;stefan-c-kremer/&quot;},5)\">5 papers</a>\n      with\n    </div>\n  </div>\n  <div class=\"coauthors\">\n    <a href=\"/stefan-c-kremer/\">Stefan C. Kremer</a>\n    <div class=\"publications\">\n      co-authored\n      <a onclick=\"getCommonPapers({&quot;value&quot;:&quot;Stefan C. Kremer&quot;,&quot;url&quot;:&quot;stefan-c-kremer/&quot;},{&quot;value&quot;:&quot;(Zhou) Bryan Bai&quot;,&quot;url&quot;:&quot;zhou-bryan-bai/&quot;},2)\">2 papers</a>\n      with\n    </div>\n  </div>\n  <div class=\"coauthors\">\n  </div>\n</div>\n<i id=\"distance-wait\" class=\"fa fa-spinner fa-spin\"></i>\n<div class=\"coauthor\">\n  <strong>\n    <a href=\"/zhou-bryan-bai/\">(Zhou) Bryan Bai</a>\n  </strong>\n</div>\n<script type='text/javascript'>\n//<![CDATA[\n    shareSocial = {\"title\":\"From 'Anau Mesui to (Zhou) Bryan Bai in six papers.\",\"description\":\"'Anau Mesui &rarr; Lena Waizenegger &rarr; Stephen C. Wingreen &rarr; Kim-Kwang Raymond Choo &rarr; Joel J. P. C. Rodrigues &rarr; Stefan C. Kremer &rarr; (Zhou) Bryan Bai\",\"source\":\"CsAuthors.net\"}\n    authorjsona = {\"value\":\"'Anau Mesui\",\"direct\":true,\"short\":\"-anau-mesui\",\"tokens\":[\"'Anau\",\"Mesui\"],\"id\":2043292}\n    authorjsonb = {\"value\":\"(Zhou) Bryan Bai\",\"direct\":true,\"short\":\"zhou-bryan-bai\",\"tokens\":[\"(Zhou)\",\"Bryan\",\"Bai\"],\"id\":1902831}\n//]]>\n</script>\n<strong>\n  <div id=\"path-distance\" class=\"distance\">distance = 6</div>\n</strong>\n<br/>\n<a id=\"hidedetails\" class=\"details\">\n  <i class=\"fa fa-minus-circle\"></i>\n  <i>details</i>\n</a>\n","url":"/distance/-anau-mesui/zhou-bryan-bai","title":"From 'Anau Mesui to (Zhou) Bryan Bai | csauthors.net"})";

        auto path = parsePathCSAuthors(data);
        std::string expectedNames[7] = {
            "'Anau Mesui", "Lena Waizenegger", "Stephen C. Wingreen", 
            "Kim-Kwang Raymond Choo", "Joel J. P. C. Rodrigues", "Stefan C. Kremer", 
            "(Zhou) Bryan Bai"};
        std::string expectedSlugs[7] = {
            "-anau-mesui", "lena-waizenegger", "stephen-c-wingreen", 
            "kim-kwang-raymond-choo", "joel-j-p-c-rodrigues", "stefan-c-kremer", 
            "zhou-bryan-bai"};

        REQUIRE( path.size() == 7 );
        for (int i = 0; i < 7; ++i) {
            REQUIRE( path[i].name == expectedNames[i] );
            REQUIRE( path[i].slug == expectedSlugs[i] );
        }
    }   
    SECTION( "author to themself" ) {
        // from https://www.csauthors.net/services/path/a/a
        std::string data = R"({"html":"<div class=\"coauthor\">\n  <strong>\n    <a href=\"/-anau-mesui/\">'Anau Mesui</a>\n  </strong>\n</div>\n<a id=\"showdetails\" class=\"details\">\n  <i class=\"fa fa-plus-circle\"></i>\n  <i>details</i>\n</a>\n<div id=\"details\" style=\"display:none\">\n  <div class=\"coauthors\">\n  </div>\n</div>\n<i id=\"distance-wait\" class=\"fa fa-spinner fa-spin\"></i>\n<div class=\"coauthor\">\n  <strong>\n    <a href=\"/-anau-mesui/\">'Anau Mesui</a>\n  </strong>\n</div>\n<script type='text/javascript'>\n//<![CDATA[\n    shareSocial = {\"title\":\"From 'Anau Mesui to 'Anau Mesui in zero paper.\",\"description\":\"'Anau Mesui\",\"source\":\"CsAuthors.net\"}\n    authorjsona = {\"value\":\"'Anau Mesui\",\"direct\":true,\"short\":\"-anau-mesui\",\"tokens\":[\"'Anau\",\"Mesui\"],\"id\":2043292}\n    authorjsonb = {\"value\":\"'Anau Mesui\",\"direct\":true,\"short\":\"-anau-mesui\",\"tokens\":[\"'Anau\",\"Mesui\"],\"id\":2043292}\n//]]>\n</script>\n<strong>\n  <div id=\"path-distance\" class=\"distance\">distance = 0</div>\n</strong>\n<br/>\n<a id=\"hidedetails\" class=\"details\">\n  <i class=\"fa fa-minus-circle\"></i>\n  <i>details</i>\n</a>\n","url":"/distance/-anau-mesui/-anau-mesui","title":"From 'Anau Mesui to 'Anau Mesui | csauthors.net"})";

        auto path = parsePathCSAuthors(data);

        REQUIRE( path.size() == 1 );
        REQUIRE( path[0].name == "'Anau Mesui" );
        REQUIRE( path[0].slug == "-anau-mesui" );
    }   
}
