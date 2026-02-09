#pragma once

#include <includes.h>

// https://github.com/TheSpydog/SDL_gpu_examples/
namespace UI::Tools::Shaders
{
	static const char* BasePath = NULL;
	void InitializeAssetLoader()
	{
		BasePath = SDL_GetBasePath();
	}

	SDL_GPUShader* LoadShader(
		SDL_GPUDevice* device,
		const char* shaderFilename,
		Uint32 samplerCount,
		Uint32 uniformBufferCount,
		Uint32 storageBufferCount,
		Uint32 storageTextureCount
	)
	{
		SDL_GPUShaderStage stage;
		if (SDL_strstr(shaderFilename, ".vert"))
		{
			stage = SDL_GPU_SHADERSTAGE_VERTEX;
		}
		else if (SDL_strstr(shaderFilename, ".frag"))
		{
			stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
		}
		else
		{
			SDL_Log("Invalid shader stage!");
			return NULL;
		}

		char fullPath[256];
		SDL_GPUShaderFormat backendFormats = SDL_GetGPUShaderFormats(device);
		SDL_GPUShaderFormat format = SDL_GPU_SHADERFORMAT_INVALID;
		const char* entrypoint;

		if (backendFormats & SDL_GPU_SHADERFORMAT_SPIRV) {
			SDL_snprintf(fullPath, sizeof(fullPath), "%simpl/Effects/Shaders/Compiled/SPIRV/%s.spv", BasePath, shaderFilename);
			format = SDL_GPU_SHADERFORMAT_SPIRV;
			entrypoint = "main";
		}
		else if (backendFormats & SDL_GPU_SHADERFORMAT_MSL) {
			SDL_snprintf(fullPath, sizeof(fullPath), "%simpl/Effects/Shaders/Compiled/MSL/%s.msl", BasePath, shaderFilename);
			format = SDL_GPU_SHADERFORMAT_MSL;
			entrypoint = "main0";
		}
		else if (backendFormats & SDL_GPU_SHADERFORMAT_DXIL) {
			SDL_snprintf(fullPath, sizeof(fullPath), "%simpl/Effects/Shaders/Compiled/DXIL/%s.dxil", BasePath, shaderFilename);
			format = SDL_GPU_SHADERFORMAT_DXIL;
			entrypoint = "main";
		}
		else {
			SDL_Log("%s", "Unrecognized backend shader format!");
			return NULL;
		}

		size_t codeSize;
		void* code = SDL_LoadFile(fullPath, &codeSize);
		if (code == NULL)
		{
			SDL_Log("Failed to load shader from disk! %s", fullPath);
			return NULL;
		}

		SDL_GPUShaderCreateInfo shaderInfo{};
		shaderInfo.code_size = codeSize;
		shaderInfo.code = static_cast<const Uint8*>(code);
		shaderInfo.entrypoint = entrypoint;
		shaderInfo.format = format;
		shaderInfo.stage = stage;
		shaderInfo.num_samplers = samplerCount;
		shaderInfo.num_uniform_buffers = uniformBufferCount;
		shaderInfo.num_storage_buffers = storageBufferCount;
		shaderInfo.num_storage_textures = storageTextureCount;
		shaderInfo.props = 0;

		SDL_GPUShader* shader = SDL_CreateGPUShader(device, &shaderInfo);
		if (shader == NULL)
		{
			SDL_Log("Failed to create shader!");
			SDL_free(code);
			return NULL;
		}

		SDL_free(code);
		return shader;
	}
}