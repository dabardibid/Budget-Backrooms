#pragma once

#include "OnlineSubsystemSteam.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CoreMinimal.h"
#include "ThirdParty/Steamworks/Steamv151/sdk/public/steam/steam_api.h"
#include "UBBSteamUtils.generated.h"


/*
///// WELCOME // PLEASE FUCKING READ ///////////////////////////////////////////////////////
#
# This version of the game is pretentious and I've manually updated the Steam SDK to
# whatever the fucking latest is, just so I can benefit the peakest documentation
# Steam has to offer. 
#
# As for updating on your end, go to your Unreal Engine installation folder, then:
# 1. Navigate to Engine/Source/ThirdParty/Steamworks/
# 2. Make a new folder with the version you want to update to, for example "Steamv162"
# 3. Download the Steamworks SDK from https://partner.steamgames.com/downloads/steamworks_sdk.zip
# 4. Extract the SDK and copy the "sdk" folder into your newly created Steamworks version folder
# (make sure to filter out linux maybe ihihihihi)
# 5. Edit Steamworks.build.cs || Edit 'double SteamVersionNumber = 1.41;' to whatever version you updated to.
# 6. Enjoy.
#
#
# 
# 11:06PM 06.09.2025 - NEVER FUCKING MIND WE DO NOT UPDATE ANYMORE THE GAME DOES NOT START.
#
#
////////////////////////////////////////////////////////////////////////////////////////////
*/




UENUM(BlueprintType)
enum class ESteamNotificationPosition : uint8 { 
    TopLeft UMETA(DisplayName = "Top Left"),
    TopRight UMETA(DisplayName = "Top Right"),
    BottomLeft UMETA(DisplayName = "Bottom Left"),
    BottomRight UMETA(DisplayName = "Bottom Right")
};

// Maps to the dialog names accepted by ISteamFriends::ActivateGameOverlayToUser
UENUM(BlueprintType)
enum class ESteamUserOverlayDialog : uint8 {
    Achievements UMETA(DisplayName = "Achievements"),
    Stats UMETA(DisplayName = "Stats"),
    Profile UMETA(DisplayName = "Profile (SteamID)"),
    Chat UMETA(DisplayName = "Chat"),
    JoinTrade UMETA(DisplayName = "Join Trade"),
    FriendAdd UMETA(DisplayName = "Friend Add"),
    FriendRemove UMETA(DisplayName = "Friend Remove"),
    FriendRequestAccept UMETA(DisplayName = "Friend Request Accept"),
    FriendRequestIgnore UMETA(DisplayName = "Friend Request Ignore")
};

UCLASS()
class BUDGETBACKROOMS_API UBBSteamUtils : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UBBSteamUtils();

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Set Steam Rich Presence", ToolTip = "Sets Steam Rich Presence with the desired args. It can be seen from the Friends List or other menus in the Steam Community.")) 
    static void SetSteamRichPresence(const FString& Key, const FString& Value);

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Steam Overlay Position", ToolTip = "Changes in which corner to show Steam Overlay notifications"))
    static void SetSteamOverlayNotificationPosition(ESteamNotificationPosition Position);

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (ToolTip = "Self-explanatory, toggles the Steam Overlay as if the user pressed SHIFT + TAB"))
    static void ToggleSteamOverlay();

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Steam Connection", ToolTip = "Checks whether the player has Steam active, and if the game can do a handshake with the Steam API (aka Initialization)"))
    static void CheckSteamConnection(bool& IsConnected);

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Steam Overlay", ToolTip = "Self-explanatory; Opens the user's Steam Overlay with a defined target link."))
    static void OpenSteamOverlayWithURL(const FString& URL);

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (AdvancedDisplay = "SteamID64", Keywords = "Steam Overlay User Dialog Achievements Stats Open", ToolTip = "Opens a Steam Overlay dialog (Achievements, Stats, Chat, etc.) for the local user, or for another user if their SteamID64 is given. No Unique Net Id needed. Success is false if Steam/overlay is unavailable."))
    static void OpenSteamUserOverlay(ESteamUserOverlayDialog DialogType, bool& bSuccess, const FString& SteamID64 = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose")
	static void ClearSteamRichPresence();

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Ping Host Location Lobby ms", ToolTip = "Host: where this PC sits in Steam's network, as text. Publish it with the lobby so others can estimate their ping. Steam needs a few seconds after the first call, until then it's empty."))
    static FString GetSteamPingLocation();

    UFUNCTION(BlueprintPure, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Ping Host Location Lobby ms", ToolTip = "Estimated ping in ms to a host, from the text their Get Steam Ping Location gave. -1 if unknown."))
    static int32 EstimateSteamPing(const FString& HostPingLocation);

    UFUNCTION(BlueprintPure, Category = "Budget Other Utils", meta = (Keywords = "MD5 Hash Password Fingerprint", ToolTip = "Turns a text into a fingerprint. The same text always gives the same one, but you can't read the text from it. For lobby passwords, not for real accounts."))
    static FString GetTextFingerprint(const FString& Text);
    
    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Achievement Unlock", ToolTip = "Unlocks a Steam Achievement using its API Name set in the Steamworks backend"))
    static void UnlockSteamAchievement(const FString& AchievementID);

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Achievement Clear", ToolTip = "Clears/Locks a Steam Achievement using its API Name. Mostly for debug purposes."))
    static void ClearSteamAchievement(const FString& AchievementID);
    
    UFUNCTION(BlueprintPure, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Achievement Get Status", ToolTip = "Checks if a specific Steam Achievement is unlocked currently by the user."))
    static void GetSteamAchievement(const FString& AchievementID, bool& bIsUnlocked);

    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Achievement Progress Stat Increment Decrement", ToolTip = "Adds or removes progress from a Steam INT stat, stores it, and lets Steamworks unlock the linked achievement. Configure the Progress Stat and Unlock Value in Steamworks."))
    static void AddSteamAchievementProgress(const FString& AchievementID, const FString& ProgressStatID, int32 Delta, int32 ProgressMaxForToast, bool bShowProgressToast, int32& NewProgress, bool& bSuccess);
	
    UFUNCTION(BlueprintCallable, Category = "Budget Steam // Custom BP Expose", meta = (Keywords = "Achievement Reset All Stats", ToolTip = "Resets ALL stats AND achievements. USE WITH EXTREME CAUTION! Primarily for testing."))
    static void ResetAllSteamStatsAndAchievements();

    UFUNCTION(BlueprintPure, Category = "Budget Other Utils", meta = (CompactNodeTitle = "Git Hash"))
    static FString GetGitHash();

    UFUNCTION(BlueprintPure, Category = "Budget Other Utils", meta = (CompactNodeTitle = "Git Hash Long, Very Long"))
    static FString GetGitHashLong();
};
