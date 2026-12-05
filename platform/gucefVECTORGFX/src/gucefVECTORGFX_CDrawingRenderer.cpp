/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "gucefVECTORGFX_CDrawingRenderer.h"
#include "gucefVECTORGFX_CSvgPathData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Float64
ScaleOf( const SAffine2D& t )
{
    return sqrt( fabs( t.a * t.d - t.b * t.c ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingRenderer::CDrawingRenderer( void )
    : m_renderer()         ,
      m_user()             ,
      m_device()           ,
      m_strokeUser()       ,
      m_strokeDevice()     ,
      m_clipPath()         ,
      m_drawing( GUCEF_NULL ) ,
      m_parameters()       ,
      m_target( GUCEF_NULL )  ,
      m_policy( IMAGE::BLENDPOLICY_SRGB_NAIVE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingRenderer::~CDrawingRenderer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SAffine2D
CDrawingRenderer::FitTransform( Float64 drawingWidth, Float64 drawingHeight, Float64 targetWidth, Float64 targetHeight, TDrawingFit fit )
{GUCEF_TRACE;

    if ( !( drawingWidth > 0.0 ) || !( drawingHeight > 0.0 ) )
        return SAffine2D();
    const Float64 sx = targetWidth / drawingWidth, sy = targetHeight / drawingHeight;
    if ( DRAWINGFIT_STRETCH == fit )
        return SAffine2D::Scaling( sx, sy );
    const Float64 s = sx < sy ? sx : sy;
    return SAffine2D::Translation( ( targetWidth - drawingWidth * s ) / 2.0, ( targetHeight - drawingHeight * s ) / 2.0 ).Multiply( SAffine2D::Scaling( s, s ) );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::Render( const CDrawing& drawing, const CDrawingParameters& parameters, IMAGE::CPixelMap& target, const SAffine2D& drawingToTarget, IMAGE::TBlendPolicy policy )
{GUCEF_TRACE;

    if ( GUCEF::DATATYPE_UINT8 != target.GetPixelComponentDataType() || ( IMAGE::PSF_RGBA != target.GetPixelStorageFormat() && IMAGE::PSF_BGRA != target.GetPixelStorageFormat() ) )
        return false;
    m_drawing = &drawing;
    drawing.ResolveParameters( parameters, m_parameters );
    m_target = &target;
    m_policy = policy;

    bool ok = true;
    for ( UInt32 i=0; i<drawing.GetNodeCount(); ++i )
        ok = RenderNode( drawing.GetNode( i ), drawingToTarget, GUCEF_NULL ) && ok;
    m_drawing = GUCEF_NULL;
    m_target = GUCEF_NULL;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderFit( const CDrawing& drawing, const CDrawingParameters& parameters, IMAGE::CPixelMap& target, TDrawingFit fit, IMAGE::TBlendPolicy policy )
{GUCEF_TRACE;

    return Render( drawing, parameters, target, FitTransform( drawing.GetWidth(), drawing.GetHeight(), (Float64) target.GetWidthInPixels(), (Float64) target.GetHeightInPixels(), fit ), policy );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderNodes( const GUCEF::vector< CDrawingNode* >& nodes, const SAffine2D& parent, const CCoverageMask* clip )
{GUCEF_TRACE;

    bool ok = true;
    for ( size_t i=0; i<nodes.size(); ++i )
        ok = RenderNode( *nodes[ i ], parent, clip ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderNode( const CDrawingNode& node, const SAffine2D& parent, const CCoverageMask* clip )
{GUCEF_TRACE;

    if ( !node.when.Evaluate( m_parameters ) )
        return true;
    const SAffine2D transform = node.hasTransform ? parent.Multiply( node.transform ) : parent;

    // the settings: the named style, with the ones of the node over it
    SDrawingStyleSettings settings;
    if ( node.styleName.Length() > 0 )
    {
        const CDrawingStyle* named = GUCEF_NULL != m_drawing ? m_drawing->FindStyle( node.styleName ) : GUCEF_NULL;
        if ( GUCEF_NULL == named )
            return false;
        named->Resolve( m_parameters, settings );
    }
    SDrawingStyleSettings own;
    node.style.Resolve( m_parameters, own );
    settings.Apply( own );
    Float64 opacity = settings.opacity.ResolveNumber( m_parameters, 1.0 );
    opacity = opacity < 0.0 ? 0.0 : ( opacity > 1.0 ? 1.0 : opacity );

    if ( DRAWINGNODE_SHAPE == node.kind )
        return RenderShape( node, settings, transform, (Float32) opacity, clip );

    // a group: its clip (in its own units), then its children, as one picture when the group has an opacity
    if ( !( opacity > 0.0 ) )
        return true;
    CCoverageMask* ownClip = GUCEF_NULL;
    bool ok = true;
    if ( node.clipData.Length() > 0 )
    {
        CShapePath clipShape;
        if ( !CSvgPathData::Parse( node.clipData, clipShape ) )
            return false;
        const Float64 scale = ScaleOf( transform );
        if ( !( scale > 1e-9 ) )
            return true;
        CPathFlattener::Flatten( clipShape, transform, CPathFlattener::FillTolerance(), m_clipPath );
        ownClip = GUCEF_NEW CCoverageMask();
        m_renderer.RasterizeMask( 0, 0, m_target->GetWidthInPixels(), m_target->GetHeightInPixels(), m_clipPath, FILLRULE_NON_ZERO, *ownClip );
        if ( GUCEF_NULL != clip )
            ownClip->IntersectWith( *clip );
    }
    const CCoverageMask* active = GUCEF_NULL != ownClip ? ownClip : clip;

    if ( opacity < 1.0 )
    {
        IMAGE::CPixelMap* real = m_target;
        IMAGE::TPixelMapPtr layer( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, real->GetWidthInPixels(), real->GetHeightInPixels(), real->GetPixelStorageFormat(), GUCEF::DATATYPE_UINT8 ) );
        m_target = layer.GetPointer();
        ok = RenderNodes( node.children, transform, active );
        m_target = real;
        IMAGE::CPixelMapCompositor::Blit( *layer, 0, 0, real->GetWidthInPixels(), real->GetHeightInPixels(), *real, 0, 0, (UInt8) ( opacity * 255.0 + 0.5 ), m_policy );
    }
    else
    {
        ok = RenderNodes( node.children, transform, active );
    }
    delete ownClip;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderShape( const CDrawingNode& node, const SDrawingStyleSettings& style, const SAffine2D& transform, Float32 opacity, const CCoverageMask* clip )
{GUCEF_TRACE;

    if ( !( opacity > 0.0f ) )
        return true;
    const Float64 scale = ScaleOf( transform );
    if ( !( scale > 1e-9 ) )
        return true;
    CShapePath path;
    if ( !node.BuildPath( m_parameters, path ) )
        return false;
    Float64 minX, minY, maxX, maxY;
    if ( path.IsEmpty() || !path.GetBounds( minX, minY, maxX, maxY ) )
        return true;

    // in the units of the drawing, then to the target
    CPathFlattener::Flatten( path, SAffine2D(), CPathFlattener::FillTolerance() / scale, m_user );
    m_device.AssignTransformed( m_user, transform );
    const TFillRule rule = FILLRULE_EVEN_ODD == style.fillRule ? FILLRULE_EVEN_ODD : FILLRULE_NON_ZERO;

    bool ok = true;
    CPaint strokePaint;
    bool stroked = false;
    const Float64 width = style.strokeWidth.ResolveNumber( m_parameters, 1.0 );
    if ( style.stroke.IsVisible() && width > 0.0 && style.stroke.Resolve( m_parameters, minX, minY, maxX - minX, maxY - minY, strokePaint ) )
    {
        CStrokeStyle strokeStyle;
        strokeStyle.SetWidth( width );
        if ( style.join >= 0 )
            strokeStyle.SetJoin( (TJoinStyle) style.join );
        if ( style.cap >= 0 )
            strokeStyle.SetCap( (TCapStyle) style.cap );
        strokeStyle.SetMiterLimit( style.miterLimit.ResolveNumber( m_parameters, 4.0 ) );
        if ( style.hasDashes && !style.dashes.empty() )
        {
            GUCEF::vector< Float64 > lengths;
            for ( size_t i=0; i<style.dashes.size(); ++i )
                lengths.push_back( style.dashes[ i ].ResolveNumber( m_parameters, 0.0 ) );
            strokeStyle.SetDashes( &lengths[ 0 ], (UInt32) lengths.size(), style.dashOffset.ResolveNumber( m_parameters, 0.0 ) );
        }
        CPathStroker::Stroke( m_user, strokeStyle, CPathFlattener::StrokeTolerance() / scale, m_strokeUser );
        m_strokeDevice.AssignTransformed( m_strokeUser, transform );
        stroked = true;
    }

    CPaint fillPaint;
    const bool filled = style.fill.IsVisible() && style.fill.Resolve( m_parameters, minX, minY, maxX - minX, maxY - minY, fillPaint );

    // the effects go below the shape: they follow its fill, or its stroke when it has no fill
    if ( style.hasEffects && ( filled || stroked ) )
    {
        for ( size_t i=0; i<style.effects.size(); ++i )
        {
            SShadowEffect effect;
            if ( style.effects[ i ].Resolve( m_parameters, scale, effect ) )
                ok = m_renderer.DrawShadow( *m_target, 0, 0, filled ? m_device : m_strokeDevice, filled ? rule : FILLRULE_NON_ZERO, effect, opacity, clip, m_policy ) && ok;
        }
    }
    if ( filled )
        ok = m_renderer.FillFlattened( *m_target, 0, 0, m_device, transform, rule, fillPaint, opacity, clip, m_policy ) && ok;
    if ( stroked )
        ok = m_renderer.FillFlattened( *m_target, 0, 0, m_strokeDevice, transform, FILLRULE_NON_ZERO, strokePaint, opacity, clip, m_policy ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
