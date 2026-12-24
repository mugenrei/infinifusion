---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetRenderingLibrary`
---@class unreal.rendering
---@field BeginDrawCanvasToRenderTarget GameFunction
---@field BreakSkinWeightInfo GameFunction
---@field ClearRenderTarget2D GameFunction
---@field ConvertRenderTargetToTexture2DEditorOnly GameFunction
---@field CreateRenderTarget2D GameFunction
---@field CreateRenderTarget2DArray GameFunction
---@field CreateRenderTargetVolume GameFunction
---@field DrawMaterialToRenderTarget GameFunction
---@field EndDrawCanvasToRenderTarget GameFunction
---@field ExportRenderTarget GameFunction
---@field ExportTexture2D GameFunction
---@field ImportBufferAsTexture2D GameFunction
---@field ImportFileAsTexture2D GameFunction
---@field MakeSkinWeightInfo GameFunction
---@field ReadRenderTargetPixel GameFunction
---@field ReadRenderTargetRawPixel GameFunction
---@field ReadRenderTargetRawUV GameFunction
---@field ReadRenderTargetUV GameFunction
---@field ReleaseRenderTarget2D GameFunction
---@field RenderTargetCreateStaticTexture2DEditorOnly GameFunction
---@field SetCastInsetShadowForAllAttachments GameFunction
unreal.rendering = {}

---@param TextureRenderTarget string
---@return string Canvas
---@return table Size
---@return table Context
function unreal.rendering.BeginDrawCanvasToRenderTarget(TextureRenderTarget) end

---@param InWeight table
---@return integer Bone0
---@return integer Weight0
---@return integer Bone1
---@return integer Weight1
---@return integer Bone2
---@return integer Weight2
---@return integer Bone3
---@return integer Weight3
function unreal.rendering.BreakSkinWeightInfo(InWeight) end

---@param TextureRenderTarget string
---@param ClearColor table
function unreal.rendering.ClearRenderTarget2D(TextureRenderTarget, ClearColor) end

---@param RenderTarget string
---@param Texture string
function unreal.rendering.ConvertRenderTargetToTexture2DEditorOnly(RenderTarget, Texture) end

---@param Width integer
---@param Height integer
---@param Format ETextureRenderTargetFormat
---@param ClearColor table
---@param bAutoGenerateMipMaps boolean
---@return string
function unreal.rendering.CreateRenderTarget2D(Width, Height, Format, ClearColor, bAutoGenerateMipMaps) end

---@param Width integer
---@param Height integer
---@param Slices integer
---@param Format ETextureRenderTargetFormat
---@param ClearColor table
---@param bAutoGenerateMipMaps boolean
---@return string
function unreal.rendering.CreateRenderTarget2DArray(Width, Height, Slices, Format, ClearColor, bAutoGenerateMipMaps) end

---@param Width integer
---@param Height integer
---@param Depth integer
---@param Format ETextureRenderTargetFormat
---@param ClearColor table
---@param bAutoGenerateMipMaps boolean
---@return string
function unreal.rendering.CreateRenderTargetVolume(Width, Height, Depth, Format, ClearColor, bAutoGenerateMipMaps) end

---@param TextureRenderTarget string
---@param Material string
function unreal.rendering.DrawMaterialToRenderTarget(TextureRenderTarget, Material) end

---@param Context table
function unreal.rendering.EndDrawCanvasToRenderTarget(Context) end

---@param TextureRenderTarget string
---@param FilePath string
---@param Filename string
function unreal.rendering.ExportRenderTarget(TextureRenderTarget, FilePath, Filename) end

---@param Texture string
---@param FilePath string
---@param Filename string
function unreal.rendering.ExportTexture2D(Texture, FilePath, Filename) end

---@param Buffer integer[]
---@return string
function unreal.rendering.ImportBufferAsTexture2D(Buffer) end

---@param Filename string
---@return string
function unreal.rendering.ImportFileAsTexture2D(Filename) end

---@param Bone0 integer
---@param Weight0 integer
---@param Bone1 integer
---@param Weight1 integer
---@param Bone2 integer
---@param Weight2 integer
---@param Bone3 integer
---@param Weight3 integer
---@return table
function unreal.rendering.MakeSkinWeightInfo(Bone0, Weight0, Bone1, Weight1, Bone2, Weight2, Bone3, Weight3) end

---@param TextureRenderTarget string
---@param X integer
---@param Y integer
---@return table
function unreal.rendering.ReadRenderTargetPixel(TextureRenderTarget, X, Y) end

---@param TextureRenderTarget string
---@param X integer
---@param Y integer
---@return table
function unreal.rendering.ReadRenderTargetRawPixel(TextureRenderTarget, X, Y) end

---@param TextureRenderTarget string
---@param U number
---@param V number
---@return table
function unreal.rendering.ReadRenderTargetRawUV(TextureRenderTarget, U, V) end

---@param TextureRenderTarget string
---@param U number
---@param V number
---@return table
function unreal.rendering.ReadRenderTargetUV(TextureRenderTarget, U, V) end

---@param TextureRenderTarget string
function unreal.rendering.ReleaseRenderTarget2D(TextureRenderTarget) end

---@param RenderTarget string
---@param Name string
---@param CompressionSettings TextureCompressionSettings
---@param MipSettings TextureMipGenSettings
---@return string
function unreal.rendering.RenderTargetCreateStaticTexture2DEditorOnly(RenderTarget, Name, CompressionSettings, MipSettings) end

---@param PrimitiveComponent string
---@param bCastInsetShadow boolean
---@param bLightAttachmentsAsGroup boolean
function unreal.rendering.SetCastInsetShadowForAllAttachments(PrimitiveComponent, bCastInsetShadow, bLightAttachmentsAsGroup) end
