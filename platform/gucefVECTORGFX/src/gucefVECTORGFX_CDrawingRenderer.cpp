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
ScaleOf( const CAffine2D& t )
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
      m_policy( IMAGE::BLENDPOLICY_SRGB_NAIVE ) ,
      m_instanceOpacity( 1.0f ) ,
      m_useDepth( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingRenderer::~CDrawingRenderer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAffine2D
CDrawingRenderer::FitTransform( Float64 drawingWidth, Float64 drawingHeight, Float64 targetWidth, Float64 targetHeight, TDrawingFit fit )
{GUCEF_TRACE;

    if ( !( drawingWidth > 0.0 ) || !( drawingHeight > 0.0 ) )
        return CAffine2D();
    const Float64 sx = targetWidth / drawingWidth, sy = targetHeight / drawingHeight;
    if ( DRAWINGFIT_STRETCH == fit )
        return CAffine2D::Scaling( sx, sy );
    const Float64 s = sx < sy ? sx : sy;
    return CAffine2D::Translation( ( targetWidth - drawingWidth * s ) / 2.0, ( targetHeight - drawingHeight * s ) / 2.0 ).Multiply( CAffine2D::Scaling( s, s ) );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::Render( const CDrawing& drawing, const CDrawingParameters& parameters, IMAGE::CPixelMap& target, const CAffine2D& drawingToTarget, IMAGE::TBlendPolicy policy )
{GUCEF_TRACE;

    if ( GUCEF::DATATYPE_UINT8 != target.GetPixelComponentDataType() || ( IMAGE::PSF_RGBA != target.GetPixelStorageFormat() && IMAGE::PSF_BGRA != target.GetPixelStorageFormat() ) )
        return false;
    m_drawing = &drawing;
    drawing.ResolveParameters( parameters, m_parameters );
    m_target = &target;
    m_policy = policy;
    m_instanceOpacity = 1.0f;
    m_useDepth = 0;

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
CDrawingRenderer::RenderNodes( const GUCEF::vector< CDrawingNode* >& nodes, const CAffine2D& parent, const CCoverageMask* clip )
{GUCEF_TRACE;

    bool ok = true;
    for ( size_t i=0; i<nodes.size(); ++i )
        ok = RenderNode( *nodes[ i ], parent, clip ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderNode( const CDrawingNode& node, const CAffine2D& parent, const CCoverageMask* clip )
{GUCEF_TRACE;

    if ( !node.when.Evaluate( m_parameters ) )
        return true;
    const CAffine2D transform = node.hasTransform ? parent.Multiply( node.transform ) : parent;

    // the settings: the named style, with the ones of the node over it
    SDrawingStyleSettings settings;
    if ( GUCEF_NULL == m_drawing || !m_drawing->ResolveNodeStyle( m_parameters, node, settings ) )
        return false;
    Float64 opacity = settings.opacity.ResolveNumber( m_parameters, 1.0 );
    opacity = opacity < 0.0 ? 0.0 : ( opacity > 1.0 ? 1.0 : opacity );

    if ( DRAWINGNODE_SHAPE == node.kind )
        return RenderShape( node, settings, transform, (Float32) opacity * m_instanceOpacity, clip );

    // a group, a use or a scatter: its clip (in its own units), then its content, as one picture when the node has an opacity
    if ( !( opacity > 0.0 ) )
        return true;
    CCoverageMask* ownClip = GUCEF_NULL;
    bool ok = true;
    if ( node.clipData.Length() > 0 )
    {
        CShapePath clipShape;
        if ( !node.BuildClipPath( m_parameters, clipShape ) )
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
        ok = RenderContent( node, transform, active );
        m_target = real;
        IMAGE::CPixelMapCompositor::Blit( *layer, 0, 0, real->GetWidthInPixels(), real->GetHeightInPixels(), *real, 0, 0, (UInt8) ( opacity * 255.0 + 0.5 ), m_policy );
    }
    else
    {
        ok = RenderContent( node, transform, active );
    }
    delete ownClip;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderContent( const CDrawingNode& node, const CAffine2D& transform, const CCoverageMask* clip )
{GUCEF_TRACE;

    if ( DRAWINGNODE_USE == node.kind )
        return RenderUse( node, transform, clip );
    if ( DRAWINGNODE_SCATTER == node.kind )
        return RenderScatter( node, transform, clip );
    return RenderNodes( node.children, transform, clip );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderUse( const CDrawingNode& node, const CAffine2D& transform, const CCoverageMask* clip )
{GUCEF_TRACE;

    if ( m_useDepth >= GUCEF_VECTORGFX_MAXUSEDEPTH )
        return false;
    CDrawingParameters childParameters;
    CAffine2D placement;
    if ( !node.ResolveUse( m_parameters, childParameters, placement ) )
        return true;                        // no drawing was loaded for the node, or its rectangle is empty: nothing to draw

    // the placed drawing has its own styles and parameters while its nodes are drawn
    const CDrawing* savedDrawing = m_drawing;
    CDrawingParameters savedParameters = m_parameters;
    m_drawing = node.useDrawing.GetPointer();
    m_parameters = childParameters;
    ++m_useDepth;
    bool ok = true;
    const CAffine2D childTransform = transform.Multiply( placement );
    for ( UInt32 i=0; i<m_drawing->GetNodeCount(); ++i )
        ok = RenderNode( m_drawing->GetNode( i ), childTransform, clip ) && ok;
    --m_useDepth;
    m_drawing = savedDrawing;
    m_parameters = savedParameters;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderScatter( const CDrawingNode& node, const CAffine2D& transform, const CCoverageMask* clip )
{GUCEF_TRACE;

    GUCEF::vector< CDrawingScatterInstance > instances;
    node.BuildScatter( m_parameters, instances );
    bool ok = true;
    const Float32 saved = m_instanceOpacity;
    for ( size_t i=0; i<instances.size(); ++i )
    {
        const CDrawingScatterInstance& instance = instances[ i ];
        const CAffine2D place = transform.Multiply( CAffine2D::Translation( instance.GetX(), instance.GetY() ) ).Multiply( CAffine2D::Rotation( instance.GetRotation() ) ).Multiply( CAffine2D::Scaling( instance.GetScale(), instance.GetScale() ) );
        m_instanceOpacity = saved * (Float32) instance.GetAlpha();
        ok = RenderNodes( node.children, place, clip ) && ok;
    }
    m_instanceOpacity = saved;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingRenderer::RenderShape( const CDrawingNode& node, const SDrawingStyleSettings& style, const CAffine2D& transform, Float32 opacity, const CCoverageMask* clip )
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
    CPathFlattener::Flatten( path, CAffine2D(), CPathFlattener::FillTolerance() / scale, m_user );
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
            if ( !style.effects[ i ].IsInner() && style.effects[ i ].Resolve( m_parameters, scale, effect ) )
                ok = m_renderer.DrawShadow( *m_target, 0, 0, filled ? m_device : m_strokeDevice, filled ? rule : FILLRULE_NON_ZERO, effect, opacity, clip, m_policy ) && ok;
        }
    }
    if ( filled )
        ok = m_renderer.FillFlattened( *m_target, 0, 0, m_device, transform, rule, fillPaint, opacity, clip, m_policy ) && ok;
    // the effects that are drawn over the fill, inside the shape
    if ( filled && style.hasEffects )
    {
        for ( size_t i=0; i<style.effects.size(); ++i )
        {
            if ( !style.effects[ i ].IsInner() )
                continue;
            if ( style.effects[ i ].IsBevel() )
            {
                CBevelEffect bevel;
                if ( style.effects[ i ].ResolveBevel( m_parameters, scale, bevel ) )
                    ok = m_renderer.DrawBevel( *m_target, 0, 0, m_device, rule, bevel, opacity, clip, m_policy ) && ok;
            }
            else
            {
                SShadowEffect inner;
                if ( style.effects[ i ].Resolve( m_parameters, scale, inner ) )
                    ok = m_renderer.DrawInnerShadow( *m_target, 0, 0, m_device, rule, inner, opacity, clip, m_policy ) && ok;
            }
        }
    }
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
