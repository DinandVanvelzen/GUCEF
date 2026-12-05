/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTWORKBENCHLAYOUTPROBE_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTWORKBENCHLAYOUTPROBE_H

#include <stdlib.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#ifndef ASSETWORKBENCHLIB_H
#include "AssetWorkbenchLib.h"
#define ASSETWORKBENCHLIB_H
#endif /* ASSETWORKBENCHLIB_H ? */

namespace GUCEF {
namespace ASSETWORKBENCH {

/**
 *  The measurement of the window of the workbench in a named situation: the
 *  room the 3D view has and the layout lint findings, at the logical size the context has.
 *
 *  - surface: the draw surface of the 3D view (CViewportForm::GetSurfaceRect()), 0 when the 3D view is not shown;
 *  - surface share: the surface as a part of the window;
 *  - free share: the part of the window that is surface and not covered by a form that floats over it (the widgets placed
 *    over the 3D view: the hosts of the animation panel, the rig mapping, the clip library, the clip authoring, the chain options,
 *    the weight painting). The one-line banners and the empty state text are not counted as covering;
 *  - the lint findings of the whole window per severity (CLayoutLint with its default options).
 *
 *  Record() writes one line per measurement to the log and, when GUCEF_TEST_LAYOUT_BASELINE_REPORT names a file, appends it there.
 */
class CWorkbenchLayoutProbe
{
    public:

    struct SResult
    {
        CORE::CString situation;
        Int32 width;
        Int32 height;
        GUI::CRect surface;
        Float32 surfaceShare;
        Float32 freeShare;
        UInt32 errors;
        UInt32 warnings;
        UInt32 infos;
        GUI::TLayoutLintFindingVector findings;

        SResult( void )
            : situation(), width( 0 ), height( 0 ), surface(), surfaceShare( 0.0f ), freeShare( 0.0f ), errors( 0 ), warnings( 0 ), infos( 0 ), findings()
        {
        }
    };
    typedef struct SResult TResult;

    /** Measures the window as the last frame laid it out; false without a context or a viewport */
    static bool Measure( CWorkbenchShell& shell, GUI::CGUIContext& context, const CORE::CString& situation, TResult& result )
    {
        result = TResult();
        result.situation = situation;
        result.width = (Int32) context.GetLogicalWidth();
        result.height = (Int32) context.GetLogicalHeight();
        GUI::CViewportForm* viewport = shell.GetViewport();
        if ( GUCEF_NULL == viewport || result.width <= 0 || result.height <= 0 )
            return false;
        const Float32 window = (Float32) result.width * (Float32) result.height;
        GUI::CWidget* viewportRoot = viewport->GetRootWidget();
        const bool shown = GUCEF_NULL != viewportRoot && viewportRoot->IsEffectivelyVisible();
        if ( shown )
            result.surface = viewport->GetSurfaceRect();
        if ( result.surface.width > 0 && result.surface.height > 0 )
        {
            result.surfaceShare = (Float32) result.surface.width * (Float32) result.surface.height / window;

            // what floats over the surface: the visible children of the host of the 3D view, except the view and the one-line texts
            GUCEF::vector< GUI::CRect > covers;
            GUI::CWidget* host = viewportRoot->GetParentWidget();
            if ( GUCEF_NULL != host )
            {
                const GUI::CWidget::TWidgetVector& children = host->GetChildren();
                for ( size_t i=0; i<children.size(); ++i )
                {
                    const GUI::CWidget* child = children[ i ];
                    if ( GUCEF_NULL == child || child == viewportRoot || !child->IsEffectivelyVisible() )
                        continue;
                    if ( "EmptyState" == child->GetName() || "RigEditBanner" == child->GetName() )
                        continue;
                    covers.push_back( child->GetRect() );
                }
            }
            // the free part on a grid of 4 pixels: what no cover takes
            const Int32 step = 4;
            UInt32 free = 0, total = 0;
            for ( Int32 y=result.surface.top + step / 2; y<result.surface.Bottom(); y+=step )
            {
                for ( Int32 x=result.surface.left + step / 2; x<result.surface.Right(); x+=step )
                {
                    ++total;
                    bool covered = false;
                    for ( size_t c=0; c<covers.size() && !covered; ++c )
                        covered = x >= covers[ c ].left && x < covers[ c ].Right() && y >= covers[ c ].top && y < covers[ c ].Bottom();
                    if ( !covered )
                        ++free;
                }
            }
            result.freeShare = 0 == total ? 0.0f : result.surfaceShare * (Float32) free / (Float32) total;
        }

        GUI::CLayoutLint lint;
        GUI::CLayoutLintOptions options;
        lint.Run( context, options, result.findings );
        for ( size_t i=0; i<result.findings.size(); ++i )
        {
            if ( GUI::LAYOUTLINTSEVERITY_ERROR == result.findings[ i ].severity )
                ++result.errors;
            else
            if ( GUI::LAYOUTLINTSEVERITY_WARNING == result.findings[ i ].severity )
                ++result.warnings;
            else
                ++result.infos;
        }
        return true;
    }

    static CORE::CString Percent( Float32 share )
    {
        const Int32 tenths = (Int32) ( share * 1000.0f + 0.5f );
        return CORE::Int32ToString( tenths / 10 ) + "." + CORE::Int32ToString( tenths % 10 ) + " %";
    }

    /** "<situation> at <w>x<h>: 3D view <w>x<h>, <share> of the window, <free> free; lint <e> errors, <w> warnings, <i> info" */
    static CORE::CString Describe( const TResult& result )
    {
        return result.situation + " at " + CORE::Int32ToString( result.width ) + "x" + CORE::Int32ToString( result.height ) + ": 3D view " +
               CORE::Int32ToString( result.surface.width ) + "x" + CORE::Int32ToString( result.surface.height ) + ", " + Percent( result.surfaceShare ) +
               " of the window, " + Percent( result.freeShare ) + " free; lint " + CORE::UInt32ToString( result.errors ) + " errors, " +
               CORE::UInt32ToString( result.warnings ) + " warnings, " + CORE::UInt32ToString( result.infos ) + " info";
    }

    /** The line of the measurement in the log, the worst findings with it, and in the report file of GUCEF_TEST_LAYOUT_BASELINE_REPORT */
    static void Record( const CORE::CString& label, const TResult& result )
    {
        const CORE::CString line = "LayoutBaseline " + label + " " + Describe( result );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, line );
        if ( result.errors + result.warnings > 0 )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LayoutBaseline findings: " << GUI::CLayoutLint::Report( result.findings, 12 ) );
        const char* reportPath = ::getenv( "GUCEF_TEST_LAYOUT_BASELINE_REPORT" );
        if ( GUCEF_NULL != reportPath && '\0' != *reportPath )
        {
            CORE::CFileAccess file( reportPath, "ab" );
            if ( file.IsValid() )
            {
                const CORE::CString text = line + "\n";
                file.Write( text.C_String(), 1, text.ByteSize() - 1 );
            }
        }
    }
};

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTWORKBENCHLAYOUTPROBE_H ? */
