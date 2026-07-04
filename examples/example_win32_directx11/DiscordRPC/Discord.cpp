#include "Discord.h"
#include <chrono>
#include <cstring> // Included for memset
#include "../DiscordSDK/src/discord_rpc.h"

static int64_t eptime =
std::chrono::duration_cast<std::chrono::seconds>(
    std::chrono::system_clock::now().time_since_epoch()
).count();

void Discord::Initialize()
{
    DiscordEventHandlers handlers;
    memset(&handlers, 0, sizeof(handlers));

    // Initializing with your application Client ID
    Discord_Initialize("1517066988353224796", &handlers, 1, NULL);

    Update();
}

void Discord::Update()
{
    DiscordRichPresence rpc;
    memset(&rpc, 0, sizeof(rpc));

    // Core status text
    rpc.details = "Playing Insane Cheats";
    rpc.state = "Main Menu";
    rpc.startTimestamp = eptime; // Adds a "Elapsed Time" timer

    // Image Setup - Replaced local asset key with your direct external image URL
    rpc.largeImageKey = "https://files.catbox.moe/ur6om0.jpg"; // <-- Paste your direct image link here
    rpc.largeImageText = "Insane Cheats Launcher";

    rpc.smallImageKey = "icon";
    rpc.smallImageText = "v1.0";

    // Button Configs
    // Note: Legacy C-RPC expects buttons formatted as structured button pointers or JSON config mappings depending on your SDK build variant.
    // If your discord_rpc.h variant exposes button structs, populate them like this:

    rpc.button1_label = "Join Our Discord";
    rpc.button1_url = "https://discord.gg/jZC2y7Xnqu";
}
    