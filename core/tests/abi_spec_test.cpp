//  Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
//  Unless required by applicable law or agreed to in writing, software
//  distributed under the License is distributed on an "AS IS" BASIS,
//  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  See the License for the specific language governing permissions and
//  limitations under the License.
//
//  Contributors:
//  Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//

#include <gtest/gtest.h>

#include <string_view>

#include "tloat/core/abi_spec.h"

// ABI error codes are part of the public C interface. Pin their numeric values
// so a later refactor cannot silently change binary compatibility.
TEST(AbiSpecTest, SuccessAndCommonErrorsHaveStableValues) {
    EXPECT_EQ(Tloat_Success, 0);
    EXPECT_EQ(Tloat_Error_Unknown, -1);
    EXPECT_EQ(Tloat_Error_InvalidArgument, -2);
    EXPECT_EQ(Tloat_Error_OutOfMemory, -3);
    EXPECT_EQ(Tloat_Error_NotFound, -9);
}

TEST(AbiSpecTest, DomainErrorsHaveStableValues) {
    EXPECT_EQ(Tloat_Error_TensorShapeMismatch, -100);
    EXPECT_EQ(Tloat_Error_DeviceNotFound, -200);
    EXPECT_EQ(Tloat_Error_KernelNotFound, -301);
    EXPECT_EQ(Tloat_Error_GraphBuildFailed, -400);
    EXPECT_EQ(Tloat_Error_NoGrad, -600);
}

TEST(AbiSpecTest, TLOAT_RETURN_MESSAGE_BUFFER_SIZEIsStable) {
    EXPECT_EQ(TLOAT_RETURN_MESSAGE_BUFFER_SIZE, 1024);
}

TEST(AbiSpecTest, GetMessageReturnsACString) {
    const char* message = t_abi_get_message();
    ASSERT_NE(message, nullptr);
    EXPECT_LE(std::string_view(message).size(),
              static_cast<std::size_t>(TLOAT_RETURN_MESSAGE_BUFFER_SIZE - 1));
}
