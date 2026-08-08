/**
 * @file main.cpp
 * @brief
 */

import cms;
import ccc.pipe_operator_helper;

int main(int argc, char* argv[])
{
    using namespace ccc::pipe_operator_helper;

    return cms::arg_pase::app_main(argc, argv) > to_underlying();
}
