#define SDL_MAIN_HANDLED  // VS2022中避免SDL接管main函数
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>

#pragma execution_character_set("utf-8")

/* 常量 */
// 屏幕尺寸常量
constexpr int kScreenWidth{ 1280 };
constexpr int kScreenHeight{ 720 };

/* 函数原型 */
// 启动SDL，创建窗口
bool init();
// 加载媒体
bool loadMedia();
// 释放媒体，同时关闭SDL
void close();

/* Global Variables */
// 渲染窗口
SDL_Window* gWindow{ nullptr };
// 窗口表面
SDL_Surface* gHelloWorld{ nullptr };
// 加载图片，并且在屏幕上显示
SDL_Renderer* gRenderer{ nullptr };
// 加载纹理
SDL_Texture* gTexture{ nullptr };

/* 函数实现 */
bool init() {
    // 初始化标志
    bool success{ true };
    // 初始化SDL
    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        SDL_Log("SDL不能初始化! SDL错误: %s\n", SDL_GetError());
        success = false;
    }
    else {
        gWindow = SDL_CreateWindow("SDL3 教程: 你好 SDL", kScreenWidth, kScreenHeight, 0);// 创建窗口
        if ( gWindow == nullptr) {
            SDL_Log("窗口无法创建! SDL错误: %s\n", SDL_GetError());
            success = false;
        }
    }

    return success;
}

bool loadMedia() {
    // 文件加载标志
    bool success{ true };
    // 加载splash图片
    std::string imagePath{ "1.bmp" };
    gHelloWorld = SDL_LoadBMP(imagePath.c_str());
    if (gHelloWorld == nullptr) {
        SDL_Log("无法加载图片 %s! SDL错误: %s\n", imagePath.c_str(), SDL_GetError());
        success = false;
    }

    // 创建渲染器
    gRenderer = SDL_CreateRenderer(gWindow, nullptr);
    if (gRenderer == nullptr) {
        SDL_Log("Renderer 无法创建! SDL错误: %s\n", SDL_GetError());
        // 处理渲染器创建失败的情况
        return false;
    }

    gTexture = SDL_CreateTextureFromSurface(gRenderer, gHelloWorld);
    if (gTexture == nullptr) {
        SDL_Log("无法从 surface 创建 texture! SDL错误: %s\n", SDL_GetError());
        success = false;
    }

    return success;
}

void close() {
    // 销毁纹理
    SDL_DestroyTexture(gTexture);
    // 销毁渲染器
    SDL_DestroyRenderer(gRenderer);
    // 清除surface
    SDL_DestroySurface(gHelloWorld);
    // 销毁窗口
    SDL_DestroyWindow(gWindow);
    gWindow = nullptr;
    gHelloWorld = nullptr;
    gRenderer = nullptr;
    gTexture = nullptr;
    // 退出SDL子系统
    SDL_Quit();
}

int main(int argc, char* args[]) {
    // 推出代码
    int exitCode{ 0 };
    // 初始化
    if (init() == false) {
        SDL_Log("不能初始化程序!\n");
        exitCode = 1;
    }
    else {
        // 加载媒体
        if (loadMedia() == false) {
            SDL_Log("无法加载媒体!\n");
            exitCode = 2;
        }
        else {
            // 退出标志
            bool quit{ false };
            // 事件数据
            SDL_Event e;
            SDL_zero(e);
            // 主循环
            /**
             *Process user input
             *Update the game's logic
             *Render the game objects
             */
            while (quit == false) {
                // 获取事件数据
                while (SDL_PollEvent(&e) == true) {
                    // 如果事件是退出事件
                    if (e.type == SDL_EVENT_QUIT) {
                        // 结束主循环
                        quit = true;
                    }
                }

                // 清除窗口
                SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
                SDL_RenderClear(gRenderer);

                SDL_FRect destRect;
                destRect.x = 0;
                destRect.y = 0;
                destRect.w = kScreenWidth;
                destRect.h = kScreenHeight;
                SDL_RenderTexture(gRenderer, gTexture, nullptr, &destRect);

                SDL_RenderPresent(gRenderer);
            }
        }
    }

    // 释放资源
    close();
    return exitCode;
}
