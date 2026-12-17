ROOT_ANDROID := $(call my-dir)
include $(SDL_ROOT)/Android.mk
LOCAL_PATH := $(ROOT_ANDROID)
include $(CLEAR_VARS)
LOCAL_MODULE := cuphead_core
LOCAL_SRC_FILES := ../../core/target/aarch64-linux-android/release/libcuphead_core.a
include $(PREBUILT_STATIC_LIBRARY)
include $(CLEAR_VARS)
LOCAL_MODULE := main
LOCAL_CPPFLAGS := -std=c++17 -fexceptions -frtti
LOCAL_C_INCLUDES := $(SDL_ROOT)/include $(LOCAL_PATH)/../../shared $(LOCAL_PATH)/../../third_party/stb
LOCAL_SRC_FILES := $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/src/*.cpp $(LOCAL_PATH)/../../shared/*.cpp))
LOCAL_SHARED_LIBRARIES := SDL2
LOCAL_STATIC_LIBRARIES := cuphead_core
LOCAL_LDFLAGS := -Wl,--wrap=SDL_RenderPresent
LOCAL_LDLIBS := -llog -landroid -ldl -lm
include $(BUILD_SHARED_LIBRARY)
