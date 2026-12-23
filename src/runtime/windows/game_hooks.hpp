#pragma once

namespace infinifusion::runtime::windows {

struct ApiRuntime;
class EntryHooks;

bool hook_tick(EntryHooks& hooks);
bool hook_postload(EntryHooks& hooks);
bool hook_component_copy(EntryHooks& hooks);
bool hook_unite_parser(EntryHooks& hooks);
bool hook_script_bodies(EntryHooks& hooks);

void offer_rules(EntryHooks& hooks, ApiRuntime& api);

}
