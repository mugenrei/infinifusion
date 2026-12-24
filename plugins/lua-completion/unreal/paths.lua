---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `BlueprintPathsLibrary`
---@class unreal.paths
---@field AutomationDir GameFunction
---@field AutomationLogDir GameFunction
---@field AutomationTransientDir GameFunction
---@field BugItDir GameFunction
---@field ChangeExtension GameFunction
---@field CloudDir GameFunction
---@field CollapseRelativeDirectories GameFunction
---@field Combine GameFunction
---@field ConvertFromSandboxPath GameFunction
---@field ConvertRelativePathToFull GameFunction
---@field ConvertToSandboxPath GameFunction
---@field CreateTempFilename GameFunction
---@field DiffDir GameFunction
---@field DirectoryExists GameFunction
---@field EngineConfigDir GameFunction
---@field EngineContentDir GameFunction
---@field EngineDir GameFunction
---@field EngineIntermediateDir GameFunction
---@field EnginePluginsDir GameFunction
---@field EngineSavedDir GameFunction
---@field EngineSourceDir GameFunction
---@field EngineUserDir GameFunction
---@field EngineVersionAgnosticUserDir GameFunction
---@field EnterpriseDir GameFunction
---@field EnterpriseFeaturePackDir GameFunction
---@field EnterprisePluginsDir GameFunction
---@field FeaturePackDir GameFunction
---@field FileExists GameFunction
---@field GameAgnosticSavedDir GameFunction
---@field GameDevelopersDir GameFunction
---@field GameSourceDir GameFunction
---@field GameUserDeveloperDir GameFunction
---@field GeneratedConfigDir GameFunction
---@field GetBaseFilename GameFunction
---@field GetCleanFilename GameFunction
---@field GetEditorLocalizationPaths GameFunction
---@field GetEngineLocalizationPaths GameFunction
---@field GetExtension GameFunction
---@field GetGameLocalizationPaths GameFunction
---@field GetInvalidFileSystemChars GameFunction
---@field GetPath GameFunction
---@field GetProjectFilePath GameFunction
---@field GetPropertyNameLocalizationPaths GameFunction
---@field GetRelativePathToRoot GameFunction
---@field GetRestrictedFolderNames GameFunction
---@field GetToolTipLocalizationPaths GameFunction
---@field HasProjectPersistentDownloadDir GameFunction
---@field IsDrive GameFunction
---@field IsProjectFilePathSet GameFunction
---@field IsRelative GameFunction
---@field IsRestrictedPath GameFunction
---@field IsSamePath GameFunction
---@field LaunchDir GameFunction
---@field MakePathRelativeTo GameFunction
---@field MakePlatformFilename GameFunction
---@field MakeStandardFilename GameFunction
---@field MakeValidFileName GameFunction
---@field NormalizeDirectoryName GameFunction
---@field NormalizeFilename GameFunction
---@field ProfilingDir GameFunction
---@field ProjectConfigDir GameFunction
---@field ProjectContentDir GameFunction
---@field ProjectDir GameFunction
---@field ProjectIntermediateDir GameFunction
---@field ProjectLogDir GameFunction
---@field ProjectModsDir GameFunction
---@field ProjectPersistentDownloadDir GameFunction
---@field ProjectPluginsDir GameFunction
---@field ProjectSavedDir GameFunction
---@field ProjectUserDir GameFunction
---@field RemoveDuplicateSlashes GameFunction
---@field RootDir GameFunction
---@field SandboxesDir GameFunction
---@field ScreenShotDir GameFunction
---@field SetExtension GameFunction
---@field SetProjectFilePath GameFunction
---@field ShaderWorkingDir GameFunction
---@field ShouldSaveToUserDir GameFunction
---@field SourceConfigDir GameFunction
---@field Split GameFunction
---@field ValidatePath GameFunction
---@field VideoCaptureDir GameFunction
unreal.paths = {}

---@return string
function unreal.paths.AutomationDir() end

---@return string
function unreal.paths.AutomationLogDir() end

---@return string
function unreal.paths.AutomationTransientDir() end

---@return string
function unreal.paths.BugItDir() end

---@param InPath string
---@param InNewExtension string
---@return string
function unreal.paths.ChangeExtension(InPath, InNewExtension) end

---@return string
function unreal.paths.CloudDir() end

---@param InPath string
---@return boolean
---@return string OutPath
function unreal.paths.CollapseRelativeDirectories(InPath) end

---@param InPaths string[]
---@return string
function unreal.paths.Combine(InPaths) end

---@param InPath string
---@param InSandboxName string
---@return string
function unreal.paths.ConvertFromSandboxPath(InPath, InSandboxName) end

---@param InPath string
---@param InBasePath string
---@return string
function unreal.paths.ConvertRelativePathToFull(InPath, InBasePath) end

---@param InPath string
---@param InSandboxName string
---@return string
function unreal.paths.ConvertToSandboxPath(InPath, InSandboxName) end

---@param Path string
---@param Prefix string
---@param Extension string
---@return string
function unreal.paths.CreateTempFilename(Path, Prefix, Extension) end

---@return string
function unreal.paths.DiffDir() end

---@param InPath string
---@return boolean
function unreal.paths.DirectoryExists(InPath) end

---@return string
function unreal.paths.EngineConfigDir() end

---@return string
function unreal.paths.EngineContentDir() end

---@return string
function unreal.paths.EngineDir() end

---@return string
function unreal.paths.EngineIntermediateDir() end

---@return string
function unreal.paths.EnginePluginsDir() end

---@return string
function unreal.paths.EngineSavedDir() end

---@return string
function unreal.paths.EngineSourceDir() end

---@return string
function unreal.paths.EngineUserDir() end

---@return string
function unreal.paths.EngineVersionAgnosticUserDir() end

---@return string
function unreal.paths.EnterpriseDir() end

---@return string
function unreal.paths.EnterpriseFeaturePackDir() end

---@return string
function unreal.paths.EnterprisePluginsDir() end

---@return string
function unreal.paths.FeaturePackDir() end

---@param InPath string
---@return boolean
function unreal.paths.FileExists(InPath) end

---@return string
function unreal.paths.GameAgnosticSavedDir() end

---@return string
function unreal.paths.GameDevelopersDir() end

---@return string
function unreal.paths.GameSourceDir() end

---@return string
function unreal.paths.GameUserDeveloperDir() end

---@return string
function unreal.paths.GeneratedConfigDir() end

---The name without its ending. `bRemovePath` false keeps the folder.
---@param InPath string
---@param bRemovePath boolean
---@return string
function unreal.paths.GetBaseFilename(InPath, bRemovePath) end

---@param InPath string
---@return string
function unreal.paths.GetCleanFilename(InPath) end

---@return string[]
function unreal.paths.GetEditorLocalizationPaths() end

---@return string[]
function unreal.paths.GetEngineLocalizationPaths() end

---@param InPath string
---@param bIncludeDot boolean
---@return string
function unreal.paths.GetExtension(InPath, bIncludeDot) end

---@return string[]
function unreal.paths.GetGameLocalizationPaths() end

---@return string
function unreal.paths.GetInvalidFileSystemChars() end

---@param InPath string
---@return string
function unreal.paths.GetPath(InPath) end

---@return string
function unreal.paths.GetProjectFilePath() end

---@return string[]
function unreal.paths.GetPropertyNameLocalizationPaths() end

---@return string
function unreal.paths.GetRelativePathToRoot() end

---@return string[]
function unreal.paths.GetRestrictedFolderNames() end

---@return string[]
function unreal.paths.GetToolTipLocalizationPaths() end

---@return boolean
function unreal.paths.HasProjectPersistentDownloadDir() end

---@param InPath string
---@return boolean
function unreal.paths.IsDrive(InPath) end

---@return boolean
function unreal.paths.IsProjectFilePathSet() end

---@param InPath string
---@return boolean
function unreal.paths.IsRelative(InPath) end

---@param InPath string
---@return boolean
function unreal.paths.IsRestrictedPath(InPath) end

---@param PathA string
---@param PathB string
---@return boolean
function unreal.paths.IsSamePath(PathA, PathB) end

---@return string
function unreal.paths.LaunchDir() end

---@param InPath string
---@param InRelativeTo string
---@return boolean
---@return string OutPath
function unreal.paths.MakePathRelativeTo(InPath, InRelativeTo) end

---@param InPath string
---@return string OutPath
function unreal.paths.MakePlatformFilename(InPath) end

---@param InPath string
---@return string OutPath
function unreal.paths.MakeStandardFilename(InPath) end

---@param inString string
---@param InReplacementChar string
---@return string
function unreal.paths.MakeValidFileName(inString, InReplacementChar) end

---@param InPath string
---@return string OutPath
function unreal.paths.NormalizeDirectoryName(InPath) end

---@param InPath string
---@return string OutPath
function unreal.paths.NormalizeFilename(InPath) end

---@return string
function unreal.paths.ProfilingDir() end

---@return string
function unreal.paths.ProjectConfigDir() end

---@return string
function unreal.paths.ProjectContentDir() end

---@return string
function unreal.paths.ProjectDir() end

---@return string
function unreal.paths.ProjectIntermediateDir() end

---@return string
function unreal.paths.ProjectLogDir() end

---@return string
function unreal.paths.ProjectModsDir() end

---@return string
function unreal.paths.ProjectPersistentDownloadDir() end

---@return string
function unreal.paths.ProjectPluginsDir() end

---@return string
function unreal.paths.ProjectSavedDir() end

---@return string
function unreal.paths.ProjectUserDir() end

---@param InPath string
---@return string OutPath
function unreal.paths.RemoveDuplicateSlashes(InPath) end

---@return string
function unreal.paths.RootDir() end

---@return string
function unreal.paths.SandboxesDir() end

---@return string
function unreal.paths.ScreenShotDir() end

---@param InPath string
---@param InNewExtension string
---@return string
function unreal.paths.SetExtension(InPath, InNewExtension) end

---@param NewGameProjectFilePath string
function unreal.paths.SetProjectFilePath(NewGameProjectFilePath) end

---@return string
function unreal.paths.ShaderWorkingDir() end

---@return boolean
function unreal.paths.ShouldSaveToUserDir() end

---@return string
function unreal.paths.SourceConfigDir() end

---Folder, name and ending of a path.
---@param InPath string
---@return string PathPart
---@return string FilenamePart
---@return string ExtensionPart
function unreal.paths.Split(InPath) end

---@param InPath string
---@return boolean bDidSucceed
---@return string OutReason
function unreal.paths.ValidatePath(InPath) end

---@return string
function unreal.paths.VideoCaptureDir() end
