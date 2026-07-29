/**
 * @file main.cpp
 * @brief
 */

import cms.app;
import ccc.pipe_operator_helper;

int main(int argc, char* argv[])
{
    using namespace ccc::pipe_operator_helper;

    return cms::arg_pase::app_main(argc, argv) > cast_to<int>();
}
