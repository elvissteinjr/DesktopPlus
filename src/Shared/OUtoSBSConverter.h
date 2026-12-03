#pragma once

#ifndef NOMINMAX
    #define NOMINMAX
#endif
#include <d3d11.h>
#include <wrl/client.h>

#include "Vectors.h"

//This class rearranges an OU 3D texture to a SBS 3D texture
//It can also be used to just crop-copy a region of a texture until a better class for general post-processing exists
class OUtoSBSConverter
{
    private:
        Microsoft::WRL::ComPtr<ID3D11Texture2D> m_TexSBS;                 //Owned by device
        Microsoft::WRL::ComPtr<ID3D11Texture2D> m_MultiGPUTexSBSStaging;  //Staging texture, owned by device
        Microsoft::WRL::ComPtr<ID3D11Texture2D> m_MultiGPUTexSBSTarget;   //Target texture to copy to, owned by multi_gpu_device
        Vector2Int m_TexSizeSBS;
        bool m_IsTexHDR = false;

    public:
        ID3D11Texture2D* GetTexture() const; //Does not add a reference
        Vector2Int GetTextureSizeSBS() const;
        HRESULT Convert(ID3D11Device* device, ID3D11DeviceContext* device_context, ID3D11Device* multi_gpu_device, ID3D11DeviceContext* multi_gpu_device_context, 
                        ID3D11Texture2D* tex_source, int tex_source_width, int tex_source_height, int crop_x, int crop_y, int crop_width, int crop_height, bool is_tex_hdr = false);
        //Texture copy with crop  but without 3D conversion. Shouldn't be here, but is for now as the all the handling the converted textures apply to this as well
        HRESULT CopyCrop(ID3D11Device* device, ID3D11DeviceContext* device_context, ID3D11Device* multi_gpu_device, ID3D11DeviceContext* multi_gpu_device_context, 
                        ID3D11Texture2D* tex_source, int tex_source_width, int tex_source_height, int crop_x, int crop_y, int crop_width, int crop_height, bool is_tex_hdr = false);
        void CleanRefs();

};