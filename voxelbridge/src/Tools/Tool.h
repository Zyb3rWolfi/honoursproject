//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_TOOL_H
#define VOXELBRIDGE_TOOL_H
#include "Toolscontext.h"

class Tool {
public:
    virtual ~Tool() = default;

    virtual const char* Name() const = 0;
    virtual int ShortcutKey() const { return 0; } // Default: no shortcut

    virtual void OnActivate() {}
    virtual void OnDeactivate() {}

    virtual void OnUpdate(ToolContext& context) = 0;
    virtual ToolPreview GetPreview(const ToolContext& context) const {return{};}
    virtual void OnImGuiOptions(ToolContext& context) {}
};

#endif //VOXELBRIDGE_TOOL_H
