#pragma once
#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace infinifusion::unreal {

inline constexpr auto named_libraries = std::to_array<std::pair<std::string_view, std::string_view>>({
    {"achievement", "/Script/OnlineSubsystemUtils.AchievementBlueprintLibrary"},
    {"ai_blueprint_helper", "/Script/AIModule.AIBlueprintHelperLibrary"},
    {"android_permission", "/Script/AndroidPermission.AndroidPermissionFunctionLibrary"},
    {"animation", "/Script/AnimGraphRuntime.KismetAnimationLibrary"},
    {"ar", "/Script/AugmentedReality.ARBlueprintLibrary"},
    {"ar_trace_result", "/Script/AugmentedReality.ARTraceResultLibrary"},
    {"atom_category", "/Script/CriWareRuntime.AtomCategory"},
    {"atom_profile_data", "/Script/CriWareRuntime.AtomProfileData"},
    {"atom_spectrum_analyzer", "/Script/CriWareRuntime.AtomSpectrumAnalyzer"},
    {"atom_statics", "/Script/CriWareRuntime.AtomStatics"},
    {"atom_trigger_table", "/Script/CriWareRuntime.AtomTriggerTableFunctionLibrary"},
    {"audio_mixer", "/Script/AudioMixer.AudioMixerBlueprintLibrary"},
    {"bt", "/Script/AIModule.BTFunctionLibrary"},
    {"cri_ware", "/Script/CriWareRuntime.CriWareFunctionLibrary"},
    {"data_table_library", "/Script/Engine.DataTableFunctionLibrary"},
    {"eye_tracker", "/Script/EyeTracker.EyeTrackerFunctionLibrary"},
    {"foliage_statistics", "/Script/Foliage.FoliageStatistics"},
    {"gameplay_statics", "/Script/Engine.GameplayStatics"},
    {"gameplay_tag", "/Script/GameplayTags.BlueprintGameplayTagLibrary"},
    {"guid", "/Script/Engine.KismetGuidLibrary"},
    {"hand_keypoint_conversion", "/Script/HeadMountedDisplay.HandKeypointConversion"},
    {"head_mounted_display", "/Script/HeadMountedDisplay.HeadMountedDisplayFunctionLibrary"},
    {"health_snapshot", "/Script/Engine.HealthSnapshotBlueprintLibrary"},
    {"image_write", "/Script/ImageWriteQueue.ImageWriteBlueprintLibrary"},
    {"importance_sampling", "/Script/Engine.ImportanceSamplingLibrary"},
    {"input", "/Script/Engine.KismetInputLibrary"},
    {"internationalization", "/Script/Engine.KismetInternationalizationLibrary"},
    {"layers", "/Script/ActorLayerUtilities.LayersBlueprintLibrary"},
    {"leaderboard", "/Script/OnlineSubsystemUtils.LeaderboardBlueprintLibrary"},
    {"material_library", "/Script/Engine.KismetMaterialLibrary"},
    {"math", "/Script/Engine.KismetMathLibrary"},
    {"matinee_camera_shake", "/Script/GameplayCameras.MatineeCameraShakeFunctionLibrary"},
    {"media", "/Script/MediaAssets.MediaBlueprintFunctionLibrary"},
    {"mesh_vertex_painter", "/Script/Engine.MeshVertexPainterKismetLibrary"},
    {"motion_tracked_device", "/Script/HeadMountedDisplay.MotionTrackedDeviceFunctionLibrary"},
    {"net_push_model_helpers", "/Script/Engine.NetPushModelHelpers"},
    {"node_helper", "/Script/Engine.KismetNodeHelperLibrary"},
    {"paper_sprite", "/Script/Paper2D.PaperSpriteBlueprintLibrary"},
    {"paths", "/Script/Engine.BlueprintPathsLibrary"},
    {"platform", "/Script/Engine.BlueprintPlatformLibrary"},
    {"prism", "/Script/Prism.PrismFunctionLibrary"},
    {"rendering", "/Script/Engine.KismetRenderingLibrary"},
    {"slate", "/Script/UMG.SlateBlueprintLibrary"},
    {"ss_statics", "/Script/SpriteStudio6.SsStatics"},
    {"stereo_layer", "/Script/Engine.StereoLayerFunctionLibrary"},
    {"string", "/Script/Engine.KismetStringLibrary"},
    {"string_table", "/Script/Engine.KismetStringTableLibrary"},
    {"subsystem", "/Script/Engine.SubsystemBlueprintLibrary"},
    {"system", "/Script/Engine.KismetSystemLibrary"},
    {"text", "/Script/Engine.KismetTextLibrary"},
    {"tile_map", "/Script/Paper2D.TileMapBlueprintLibrary"},
    {"time_management", "/Script/TimeManagement.TimeManagementBlueprintLibrary"},
    {"turn_based", "/Script/OnlineSubsystemUtils.TurnBasedBlueprintLibrary"},
    {"user_list_entry", "/Script/UMG.UserListEntryLibrary"},
    {"user_object_list_entry", "/Script/UMG.UserObjectListEntryLibrary"},
    {"visual_logger", "/Script/Engine.VisualLoggerKismetLibrary"},
    {"voip_statics", "/Script/Engine.VOIPStatics"},
    {"widget", "/Script/UMG.WidgetBlueprintLibrary"},
    {"widget_layout", "/Script/UMG.WidgetLayoutLibrary"},
    {"xr_asset", "/Script/HeadMountedDisplay.XRAssetFunctionLibrary"},
    {"xr_loading_screen", "/Script/HeadMountedDisplay.XRLoadingScreenFunctionLibrary"},
});

inline std::string_view library_class(std::string_view name) {
    constexpr std::string_view prefix = "unreal.";
    if (!name.starts_with(prefix))
        return {};
    name.remove_prefix(prefix.size());
    const auto named = std::ranges::lower_bound(named_libraries, name, {}, [](const auto& e) { return e.first; });
    return named != named_libraries.end() && named->first == name ? named->second : std::string_view{};
}

inline bool takes_any_type(std::string_view owner, std::string_view function) {
    if (owner == "KismetArrayLibrary")
        return function != "FilterArray";
    return owner == "BlueprintMapLibrary" || owner == "BlueprintSetLibrary" ||
           (owner == "KismetSystemLibrary" &&
            (function == "SetStructurePropertyByName" || function == "SetCollisionProfileNameProperty")) ||
           (owner == "DataTableFunctionLibrary" && function == "GetDataTableRowFromName");
}
}
