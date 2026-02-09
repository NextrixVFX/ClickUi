#pragma once

#include <includes.h>
#include <impl/Tools/Shader.hxx>

namespace UI::Effects
{
    class GPUBlur
    {
    private:
        struct BlurParams {
            float resolutionX;
            float resolutionY;
            float blurRadius;
            float padding;
        };

        inline static SDL_GPUDevice* device = nullptr;
        inline static SDL_GPUGraphicsPipeline* horizontalPipeline = nullptr;
        inline static SDL_GPUGraphicsPipeline* verticalPipeline = nullptr;
        inline static SDL_GPUTexture* desktopTexture = nullptr;
        inline static SDL_GPUTexture* tempTexture = nullptr;
        inline static SDL_GPUTexture* outputTexture = nullptr;
        inline static SDL_GPUTransferBuffer* transferBuffer = nullptr;
        inline static SDL_GPUSampler* sampler = nullptr;
        inline static SDL_Texture* resultTexture = nullptr;
        inline static int screenWidth = 0;
        inline static int screenHeight = 0;

        inline static SDL_Surface* CaptureDesktop(int width, int height)
        {
            HDC hdcScreen = GetDC(NULL);
            HDC hdcMem = CreateCompatibleDC(hdcScreen);
            HBITMAP hBitmap = CreateCompatibleBitmap(hdcScreen, width, height);
            SelectObject(hdcMem, hBitmap);

            BitBlt(hdcMem, 0, 0, width, height, hdcScreen, 0, 0, SRCCOPY);

            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = width;
            bmi.bmiHeader.biHeight = -height;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            SDL_Surface* surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGBA32);
            if (surface)
            {
                GetDIBits(hdcMem, hBitmap, 0, height, surface->pixels, &bmi, DIB_RGB_COLORS);
            }

            DeleteObject(hBitmap);
            DeleteDC(hdcMem);
            ReleaseDC(NULL, hdcScreen);

            return surface;
        }

    public:
        inline static bool Initialize(SDL_Renderer* renderer)
        {
            screenWidth = GetSystemMetrics(SM_CXSCREEN);
            screenHeight = GetSystemMetrics(SM_CYSCREEN);

            // Create GPU device
            device = SDL_CreateGPUDevice(
                SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL,
                false,
                NULL
            );

            if (!device)
            {
                SDL_Log("Failed to create GPU device!");
                return false;
            }

            UI::Tools::Shaders::InitializeAssetLoader();

            // Load shaders
            SDL_GPUShader* vertShader = UI::Tools::Shaders::LoadShader(device, "Blur.vert", 0, 0, 0, 0);
            SDL_GPUShader* horizFragShader = UI::Tools::Shaders::LoadShader(device, "BlurHorizontal.frag", 0, 0, 0, 0);
            SDL_GPUShader* vertFragShader = UI::Tools::Shaders::LoadShader(device, "BlurVertical.frag", 0, 0, 0, 0);

            if (!vertShader || !horizFragShader || !vertFragShader)
            {
                SDL_Log("Failed to load shaders!");
                return false;
            }

            // Create textures
            SDL_GPUTextureCreateInfo texInfo = {};
            texInfo.type = SDL_GPU_TEXTURETYPE_2D;
            texInfo.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
            texInfo.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
            texInfo.width = screenWidth;
            texInfo.height = screenHeight;
            texInfo.layer_count_or_depth = 1;
            texInfo.num_levels = 1;

            desktopTexture = SDL_CreateGPUTexture(device, &texInfo);
            tempTexture = SDL_CreateGPUTexture(device, &texInfo);
            outputTexture = SDL_CreateGPUTexture(device, &texInfo);

            if (!desktopTexture || !tempTexture || !outputTexture)
            {
                SDL_Log("Failed to create GPU textures!");
                return false;
            }

            // Create transfer buffer - needs BOTH upload and download
            SDL_GPUTransferBufferCreateInfo transferInfo = {};
            transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;  // For upload first
            transferInfo.size = screenWidth * screenHeight * 4;

            transferBuffer = SDL_CreateGPUTransferBuffer(device, &transferInfo);

            if (!transferBuffer)
            {
                SDL_Log("Failed to create transfer buffer! Error: %s", SDL_GetError());
                return false;
            }

            // Create sampler
            SDL_GPUSamplerCreateInfo samplerInfo = {};
            samplerInfo.min_filter = SDL_GPU_FILTER_LINEAR;
            samplerInfo.mag_filter = SDL_GPU_FILTER_LINEAR;
            samplerInfo.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
            samplerInfo.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
            samplerInfo.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
            samplerInfo.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;

            sampler = SDL_CreateGPUSampler(device, &samplerInfo);

            if (!sampler)
            {
                SDL_Log("Failed to create sampler!");
                return false;
            }

            // Create pipelines
            SDL_GPUColorTargetDescription colorTarget = {};
            colorTarget.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;

            SDL_GPUGraphicsPipelineCreateInfo pipelineInfo = {};
            pipelineInfo.vertex_shader = vertShader;
            pipelineInfo.fragment_shader = horizFragShader;
            pipelineInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
            pipelineInfo.target_info.num_color_targets = 1;
            pipelineInfo.target_info.color_target_descriptions = &colorTarget;

            horizontalPipeline = SDL_CreateGPUGraphicsPipeline(device, &pipelineInfo);

            if (!horizontalPipeline)
            {
                SDL_Log("Failed to create horizontal pipeline!");
                return false;
            }

            pipelineInfo.fragment_shader = vertFragShader;
            verticalPipeline = SDL_CreateGPUGraphicsPipeline(device, &pipelineInfo);

            if (!verticalPipeline)
            {
                SDL_Log("Failed to create vertical pipeline!");
                return false;
            }

            // Create SDL_Texture for final render
            resultTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING, screenWidth, screenHeight);

            if (!resultTexture)
            {
                SDL_Log("Failed to create result texture!");
                return false;
            }

            SDL_ReleaseGPUShader(device, vertShader);
            SDL_ReleaseGPUShader(device, horizFragShader);
            SDL_ReleaseGPUShader(device, vertFragShader);

            SDL_Log("GPU Blur initialized successfully!");
            return true;
        }


        inline static void CaptureAndBlur(float blurRadius = 5.0f)
        {
            // Capture desktop
            SDL_Surface* desktop = CaptureDesktop(screenWidth, screenHeight);
            if (!desktop) return;

            // Map transfer buffer
            void* data = SDL_MapGPUTransferBuffer(device, transferBuffer, false);
            SDL_memcpy(data, desktop->pixels, screenWidth * screenHeight * 4);
            SDL_UnmapGPUTransferBuffer(device, transferBuffer);

            // Upload to GPU
            SDL_GPUCommandBuffer* uploadCmd = SDL_AcquireGPUCommandBuffer(device);
            SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(uploadCmd);

            SDL_GPUTextureTransferInfo transferSrc = {};
            transferSrc.transfer_buffer = transferBuffer;
            transferSrc.offset = 0;

            SDL_GPUTextureRegion textureDst = {};
            textureDst.texture = desktopTexture;
            textureDst.w = screenWidth;
            textureDst.h = screenHeight;
            textureDst.d = 1;

            SDL_UploadToGPUTexture(copyPass, &transferSrc, &textureDst, false);
            SDL_EndGPUCopyPass(copyPass);
            SDL_SubmitGPUCommandBuffer(uploadCmd);

            // Apply blur
            SDL_GPUCommandBuffer* cmdbuf = SDL_AcquireGPUCommandBuffer(device);
            BlurParams params = { (float)screenWidth, (float)screenHeight, blurRadius, 0.0f };

            // Horizontal pass
            SDL_GPUColorTargetInfo colorTarget = {};
            colorTarget.texture = tempTexture;
            colorTarget.load_op = SDL_GPU_LOADOP_DONT_CARE;
            colorTarget.store_op = SDL_GPU_STOREOP_STORE;

            SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmdbuf, &colorTarget, 1, nullptr);
            SDL_BindGPUGraphicsPipeline(pass, horizontalPipeline);

            SDL_GPUTextureSamplerBinding binding = { desktopTexture, sampler };
            SDL_BindGPUFragmentSamplers(pass, 0, &binding, 1);
            SDL_PushGPUFragmentUniformData(cmdbuf, 0, &params, sizeof(params));

            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
            SDL_EndGPURenderPass(pass);

            // Vertical pass
            colorTarget.texture = outputTexture;
            pass = SDL_BeginGPURenderPass(cmdbuf, &colorTarget, 1, nullptr);
            SDL_BindGPUGraphicsPipeline(pass, verticalPipeline);

            binding.texture = tempTexture;
            SDL_BindGPUFragmentSamplers(pass, 0, &binding, 1);
            SDL_PushGPUFragmentUniformData(cmdbuf, 0, &params, sizeof(params));

            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
            SDL_EndGPURenderPass(pass);

            SDL_SubmitGPUCommandBuffer(cmdbuf);
            SDL_WaitForGPUIdle(device);

            // Download result
            SDL_GPUCommandBuffer* downloadCmd = SDL_AcquireGPUCommandBuffer(device);
            copyPass = SDL_BeginGPUCopyPass(downloadCmd);

            SDL_GPUTextureRegion textureSrc = {};
            textureSrc.texture = outputTexture;
            textureSrc.w = screenWidth;
            textureSrc.h = screenHeight;
            textureSrc.d = 1;

            SDL_GPUTextureTransferInfo transferDst = {};
            transferDst.transfer_buffer = transferBuffer;
            transferDst.offset = 0;

            SDL_DownloadFromGPUTexture(copyPass, &textureSrc, &transferDst);
            SDL_EndGPUCopyPass(copyPass);
            SDL_SubmitGPUCommandBuffer(downloadCmd);
            SDL_WaitForGPUIdle(device);

            // Update SDL_Texture
            void* pixels;
            int pitch;
            SDL_LockTexture(resultTexture, nullptr, &pixels, &pitch);

            data = SDL_MapGPUTransferBuffer(device, transferBuffer, false);
            SDL_memcpy(pixels, data, screenWidth * screenHeight * 4);
            SDL_UnmapGPUTransferBuffer(device, transferBuffer);

            SDL_UnlockTexture(resultTexture);

            SDL_DestroySurface(desktop);
        }

        inline static void Render(SDL_Renderer* renderer)
        {
            if (resultTexture)
            {
                SDL_RenderTexture(renderer, resultTexture, nullptr, nullptr);
            }
        }

        inline static void Cleanup()
        {
            if (device)
            {
                if (horizontalPipeline) SDL_ReleaseGPUGraphicsPipeline(device, horizontalPipeline);
                if (verticalPipeline) SDL_ReleaseGPUGraphicsPipeline(device, verticalPipeline);
                if (desktopTexture) SDL_ReleaseGPUTexture(device, desktopTexture);
                if (tempTexture) SDL_ReleaseGPUTexture(device, tempTexture);
                if (outputTexture) SDL_ReleaseGPUTexture(device, outputTexture);
                if (transferBuffer) SDL_ReleaseGPUTransferBuffer(device, transferBuffer);
                if (sampler) SDL_ReleaseGPUSampler(device, sampler);
                SDL_DestroyGPUDevice(device);
            }
            if (resultTexture) SDL_DestroyTexture(resultTexture);
        }
    };
}
