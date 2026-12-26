/*
 *  assetpluginUNREAL: Maps the resolved parameters of a material to a metal-roughness material of the scene by a table of rules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H
#include "assetpluginUNREAL_CUnrealMaterialSlotProbe.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#include "assetpluginUNREAL_CUnrealMaterialMapper.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "unreal";

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialMapper::Normalise( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString result;
    const CORE::CString lower = name.Lowercase();
    for ( UInt32 i=0; i<lower.Length(); ++i )
        if ( ' ' != lower[ i ] && '_' != lower[ i ] && '-' != lower[ i ] )
            result += lower[ i ];
    return result;
}

/*-------------------------------------------------------------------------*/

/** The parameters that rules have used, by the name as authored */
class CConsumed
{
    public:

    CORE::CString::StringSet names;

    void Add( const CORE::CString& name ) { names.insert( name ); }
    bool Has( const CORE::CString& name ) const { return names.find( name ) != names.end(); }
};

/*-------------------------------------------------------------------------*/

/** The first parameter of the map whose normalised name is in the list of normalised names, by the order of the list */
template< typename TMap >
static typename TMap::const_iterator
FindParameter( const TMap& parameters, const char* const* patterns )
{
    for ( UInt32 p=0; GUCEF_NULL != patterns[ p ]; ++p )
    {
        typename TMap::const_iterator i = parameters.begin();
        while ( i != parameters.end() )
        {
            if ( CUnrealMaterialMapper::Normalise( (*i).first ) == patterns[ p ] )
                return i;
            ++i;
        }
    }
    return parameters.end();
}

/*-------------------------------------------------------------------------*/

static const char* const BaseColourVectors[] = { "basecolortint", "tint", "basecolor", "albedo", "diffuse", "color", GUCEF_NULL };
static const char* const BrightnessScalars[] = { "basecolorbrightness", GUCEF_NULL };
static const char* const SaturationScalars[] = { "basecolorsaturation", GUCEF_NULL };
static const char* const RoughnessScalars[] = { "roughness", GUCEF_NULL };
static const char* const RoughnessMinScalars[] = { "roughnessmin", GUCEF_NULL };
static const char* const RoughnessMaxScalars[] = { "roughnessmax", GUCEF_NULL };
static const char* const MetallicScalars[] = { "metallic", GUCEF_NULL };
static const char* const MetallicSwitches[] = { "useormmetallic", "usemetallic", GUCEF_NULL };
static const char* const NormalStrengths[] = { "normalstrength", "normalintensity", GUCEF_NULL };
static const char* const OcclusionStrengths[] = { "aostrength", "occlusionstrength", GUCEF_NULL };
static const char* const SpecularScalars[] = { "specular", GUCEF_NULL };
static const char* const EmissiveVectors[] = { "emissivecolor", "emissive", GUCEF_NULL };
static const char* const EmissiveScalars[] = { "emissiveintensity", "emissivestrength", "emissivemultiplier", GUCEF_NULL };
static const char* const OpacityScalars[] = { "opacity", GUCEF_NULL };

/*-------------------------------------------------------------------------*/

/** What the name of a texture parameter tells about it */
enum ETextureName
{
    TEXTURENAME_UNKNOWN = 0         ,
    TEXTURENAME_BASECOLOUR          ,
    TEXTURENAME_NORMAL              ,
    TEXTURENAME_EMISSIVE            ,
    TEXTURENAME_ORM                 ,   /**< occlusion, roughness and metallic in red, green and blue */
    TEXTURENAME_RMA                 ,   /**< roughness, metallic, occlusion; also written RMO */
    TEXTURENAME_MRA                 ,   /**< metallic, roughness, occlusion; also written MRO */
    TEXTURENAME_OMR                 ,   /**< occlusion, metallic, roughness; also written AMR */
    TEXTURENAME_ROM                 ,   /**< roughness, occlusion, metallic; also written RAM */
    TEXTURENAME_MOR                 ,   /**< metallic, occlusion, roughness; also written MAR */
    TEXTURENAME_ROUGHNESS           ,
    TEXTURENAME_METALLIC            ,
    TEXTURENAME_OCCLUSION
};

/*-------------------------------------------------------------------------*/

/** Whether the texture holds the occlusion, the roughness and the metallic, in any order */
static bool
IsPackedName( ETextureName kind )
{GUCEF_TRACE;

    return TEXTURENAME_ORM == kind || TEXTURENAME_RMA == kind || TEXTURENAME_MRA == kind || TEXTURENAME_OMR == kind || TEXTURENAME_ROM == kind || TEXTURENAME_MOR == kind;
}

/*-------------------------------------------------------------------------*/

static bool
HasOneOf( const CORE::CString& text, const char* const* parts )
{GUCEF_TRACE;

    for ( UInt32 p=0; GUCEF_NULL != parts[ p ]; ++p )
        if ( text.HasSubstr( parts[ p ] ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
EndsWith( const CORE::CString& text, const char* ending )
{GUCEF_TRACE;

    const CORE::CString part( ending );
    return text.Length() >= part.Length() && text.SubstrFromRange( text.Length() - part.Length(), text.Length() ) == part;
}

/*-------------------------------------------------------------------------*/

/** By the names that master materials use, common misspellings among them */
static ETextureName
TextureNameOf( const CORE::CString& parameter )
{GUCEF_TRACE;

    static const char* const normals[] = { "normal", "normnal", GUCEF_NULL };
    static const char* const emissives[] = { "emissive", "emmisive", "emission", GUCEF_NULL };
    static const char* const colours[] = { "basecolor", "basecolour", "bsaecolor", "albedo", "diffuse", "colortexture", "colourtexture", GUCEF_NULL };
    static const char* const endings[] = { "textures", "texture", "tex", "maps", "map", GUCEF_NULL };
    const CORE::CString name = CUnrealMaterialMapper::Normalise( parameter );
    // the mask of a colour or a normal map tells where it applies: it is not the map
    const bool isMask = EndsWith( name, "mask" ) || EndsWith( name, "masks" );
    if ( HasOneOf( name, normals ) ) return isMask ? TEXTURENAME_UNKNOWN : TEXTURENAME_NORMAL;
    if ( name.HasSubstr( "orm" ) == 0 || name.HasSubstr( "aorm" ) == 0 || name.HasSubstr( "occlusionroughnessmetallic" ) >= 0 ||
         ( name.HasSubstr( "arm" ) == 0 && name.HasSubstr( "armo" ) != 0 ) ) return TEXTURENAME_ORM;
    if ( name.HasSubstr( "rma" ) == 0 || name.HasSubstr( "rmo" ) == 0 ) return TEXTURENAME_RMA;
    if ( name.HasSubstr( "mra" ) == 0 || name.HasSubstr( "mro" ) == 0 ) return TEXTURENAME_MRA;
    if ( name.HasSubstr( "omr" ) == 0 || name.HasSubstr( "amr" ) == 0 ) return TEXTURENAME_OMR;
    if ( HasOneOf( name, emissives ) ) return TEXTURENAME_EMISSIVE;
    if ( HasOneOf( name, colours ) ) return isMask ? TEXTURENAME_UNKNOWN : TEXTURENAME_BASECOLOUR;
    // short names tell something only when they are the whole name
    CORE::CString whole = name;
    for ( UInt32 e=0; GUCEF_NULL != endings[ e ] && whole == name; ++e )
    {
        const Int32 at = name.HasSubstr( endings[ e ] );
        if ( at > 0 && (UInt32) at + CORE::CString( endings[ e ] ).Length() == name.Length() )
            whole = name.SubstrToIndex( (UInt32) at, true );
    }
    if ( "color" == whole || "colour" == whole || "base" == whole || "main" == whole ) return TEXTURENAME_BASECOLOUR;
    // these orders are the start of other words: ramp, marble
    if ( "rom" == whole || "ram" == whole ) return TEXTURENAME_ROM;
    if ( "mor" == whole || "mar" == whole ) return TEXTURENAME_MOR;
    if ( "roughness" == whole ) return TEXTURENAME_ROUGHNESS;
    if ( "metallic" == whole || "metalness" == whole ) return TEXTURENAME_METALLIC;
    if ( "ao" == whole || "ambientocclusion" == whole || "occlusion" == whole ) return TEXTURENAME_OCCLUSION;
    return TEXTURENAME_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

/** The textures of the outputs of a material */
class CSlots
{
    public:

    CUnrealMaterialSlot baseColour;
    CUnrealMaterialSlot normal;
    CUnrealMaterialSlot emissive;
    CUnrealMaterialSlot roughness;
    CUnrealMaterialSlot metallic;
    CUnrealMaterialSlot occlusion;
    CUnrealMaterialSlot opacity;
    bool isBaseColourRead;              /**< from the graph, not from the names of the parameters */
    bool isEmissiveRead;
    bool isRoughnessRead;
    bool isMetallicRead;
    bool isOcclusionRead;

    CSlots( void )
        : baseColour(), normal(), emissive(), roughness(), metallic(), occlusion(), opacity()
        , isBaseColourRead( false ), isEmissiveRead( false ), isRoughnessRead( false ), isMetallicRead( false ), isOcclusionRead( false )
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** Splits the name of a texture object at its last underscore: T_Wall_ORM is T_Wall and ORM; false when it has none */
static bool
SplitObjectName( const CORE::CString& objectPath, CORE::CString& stem, CORE::CString& suffix )
{GUCEF_TRACE;

    for ( UInt32 i=objectPath.Length(); i>0; --i )
    {
        const char c = objectPath[ i-1 ];
        if ( '_' == c && i > 1 && i < objectPath.Length() )
        {
            stem = objectPath.SubstrFromRange( 0, i-1 );
            suffix = objectPath.SubstrFromRange( i, objectPath.Length() ).Lowercase();
            // the object path names the package too: its object name is the stem that counts
            for ( UInt32 p=stem.Length(); p>0; --p )
                if ( '.' == stem[ p-1 ] || '/' == stem[ p-1 ] || ':' == stem[ p-1 ] )
                {
                    stem = stem.SubstrFromRange( p, stem.Length() );
                    break;
                }
            return true;
        }
        if ( '.' == c || '/' == c || ':' == c )
            break;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  What the last word of the name of a texture object tells about it: T_Wall_BaseColor, T_Wall_ORM. The short words B, BC and D
 *  tell a base colour only in a set, next to a normal map or a packed map of the same name (T_Wall_N, T_Wall_ORM).
 */
static ETextureName
TextureNameOfObject( const CUnrealResolvedMaterial& resolved, const CORE::CString& objectPath )
{GUCEF_TRACE;

    CORE::CString stem, suffix;
    if ( !SplitObjectName( objectPath, stem, suffix ) )
        return TEXTURENAME_UNKNOWN;
    if ( "b" != suffix && "bc" != suffix && "d" != suffix )
        return TextureNameOf( suffix );
    for ( CUnrealResolvedMaterial::TTextureMap::const_iterator t = resolved.textures.begin(); t != resolved.textures.end(); ++t )
    {
        CORE::CString otherStem, otherSuffix;
        if ( !SplitObjectName( (*t).second, otherStem, otherSuffix ) || otherStem != stem )
            continue;
        const ETextureName other = TextureNameOf( otherSuffix );
        if ( "n" == otherSuffix || TEXTURENAME_NORMAL == other || IsPackedName( other ) )
            return TEXTURENAME_BASECOLOUR;
    }
    return TEXTURENAME_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

/**
 *  The texture whose parameter has the kind of name, the shortest name of several (the others are details and variants of it).
 *  When no parameter has it, the one texture whose own name has it among the parameters whose names tell nothing.
 */
static CORE::CString
TextureOfName( const CUnrealResolvedMaterial& resolved, ETextureName kind )
{GUCEF_TRACE;

    CUnrealResolvedMaterial::TTextureMap::const_iterator found = resolved.textures.end();
    for ( CUnrealResolvedMaterial::TTextureMap::const_iterator t = resolved.textures.begin(); t != resolved.textures.end(); ++t )
        if ( !(*t).second.IsNULLOrEmpty() && kind == TextureNameOf( (*t).first ) &&
             ( found == resolved.textures.end() || CUnrealMaterialMapper::Normalise( (*t).first ).Length() < CUnrealMaterialMapper::Normalise( (*found).first ).Length() ) )
            found = t;
    if ( found != resolved.textures.end() )
        return (*found).second;

    CORE::CString byObject;
    for ( CUnrealResolvedMaterial::TTextureMap::const_iterator t = resolved.textures.begin(); t != resolved.textures.end(); ++t )
    {
        if ( (*t).second.IsNULLOrEmpty() || (*t).second == byObject || TEXTURENAME_UNKNOWN != TextureNameOf( (*t).first ) || kind != TextureNameOfObject( resolved, (*t).second ) )
            continue;
        if ( !byObject.IsNULLOrEmpty() )
            return CORE::CString();     // several: which one is not told
        byObject = (*t).second;
    }
    return byObject;
}

/*-------------------------------------------------------------------------*/

/** An output of the graph, preferring the textures whose names tell it */
static CUnrealMaterialSlot
ProbeOutput( CUnrealMaterialSlotProbe& probe, const CUnrealResolvedMaterial& resolved, const char* output, ETextureName name, bool isMetalRoughness )
{GUCEF_TRACE;

    CORE::CString::StringSet preferred;
    for ( CUnrealResolvedMaterial::TTextureMap::const_iterator t = resolved.textures.begin(); t != resolved.textures.end(); ++t )
    {
        const ETextureName kind = TextureNameOf( (*t).first );
        if ( kind == name || ( isMetalRoughness && IsPackedName( kind ) ) )
            preferred.insert( (*t).second );
    }
    return probe.Probe( output, preferred );
}

/*-------------------------------------------------------------------------*/

/**
 *  The textures of the outputs, from the graph where it can be evaluated and has the output, else from the names of the parameters.
 *  Effect materials (unlit or added to the scene) keep the rules of their own: 'readGraph' is false for them.
 */
static void
FindSlots( const CUnrealResolvedMaterial& resolved, bool readGraph, const CORE::CString& name, CSlots& slots, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( readGraph && !resolved.graph.outputs.empty() )
    {
        CUnrealMaterialSlotProbe probe( resolved );
        slots.baseColour = ProbeOutput( probe, resolved, "BaseColor", TEXTURENAME_BASECOLOUR, false );
        slots.normal = ProbeOutput( probe, resolved, "Normal", TEXTURENAME_NORMAL, false );
        slots.emissive = ProbeOutput( probe, resolved, "EmissiveColor", TEXTURENAME_EMISSIVE, false );
        slots.roughness = ProbeOutput( probe, resolved, "Roughness", TEXTURENAME_ROUGHNESS, true );
        slots.metallic = ProbeOutput( probe, resolved, "Metallic", TEXTURENAME_METALLIC, true );
        slots.occlusion = ProbeOutput( probe, resolved, "AmbientOcclusion", TEXTURENAME_OCCLUSION, true );
        if ( "BLEND_Masked" == resolved.blendMode )
            slots.opacity = ProbeOutput( probe, resolved, "OpacityMask", TEXTURENAME_UNKNOWN, false );
        else
        if ( "BLEND_Translucent" == resolved.blendMode || "BLEND_AlphaComposite" == resolved.blendMode || "BLEND_AlphaHoldout" == resolved.blendMode )
            slots.opacity = ProbeOutput( probe, resolved, "Opacity", TEXTURENAME_UNKNOWN, false );
        slots.isBaseColourRead = slots.baseColour.IsKnown();
        slots.isEmissiveRead = slots.emissive.IsKnown();
        slots.isRoughnessRead = slots.roughness.IsKnown();
        slots.isMetallicRead = slots.metallic.IsKnown();
        slots.isOcclusionRead = slots.occlusion.IsKnown();
        const CORE::CString problem = probe.GetProblem();
        if ( !problem.IsNULLOrEmpty() )
            report.AddInfo( SourceName, name, "the textures of the outputs of the material graph that need " + problem + " are told by the names of their parameters and textures" );
    }

    CORE::CString texture;
    if ( !slots.baseColour.IsKnown() && !( texture = TextureOfName( resolved, TEXTURENAME_BASECOLOUR ) ).IsNULLOrEmpty() )
        slots.baseColour = CUnrealMaterialSlot::Of( texture, -1, 1.0f );
    if ( !slots.normal.IsKnown() && !( texture = TextureOfName( resolved, TEXTURENAME_NORMAL ) ).IsNULLOrEmpty() )
        slots.normal = CUnrealMaterialSlot::Of( texture, -1, 1.0f );
    if ( !slots.emissive.IsKnown() && !( texture = TextureOfName( resolved, TEXTURENAME_EMISSIVE ) ).IsNULLOrEmpty() )
        slots.emissive = CUnrealMaterialSlot::Of( texture, -1, 1.0f );

    // the packed maps by the order of their channels, else a map of its own
    static const ETextureName packedNames[ 6 ] = { TEXTURENAME_ORM, TEXTURENAME_RMA, TEXTURENAME_MRA, TEXTURENAME_OMR, TEXTURENAME_ROM, TEXTURENAME_MOR };
    // of the roughness, the metallic and the occlusion
    static const Int32 channels[ 6 ][ 3 ] = { { 1, 2, 0 }, { 0, 1, 2 }, { 1, 0, 2 }, { 2, 1, 0 }, { 0, 2, 1 }, { 2, 0, 1 } };
    static const ETextureName ownNames[ 3 ] = { TEXTURENAME_ROUGHNESS, TEXTURENAME_METALLIC, TEXTURENAME_OCCLUSION };
    CUnrealMaterialSlot* const targets[ 3 ] = { &slots.roughness, &slots.metallic, &slots.occlusion };
    for ( UInt32 o=0; o<3; ++o )
    {
        if ( targets[ o ]->IsKnown() )
            continue;
        for ( UInt32 p=0; p<6 && !targets[ o ]->IsKnown(); ++p )
            if ( !( texture = TextureOfName( resolved, packedNames[ p ] ) ).IsNULLOrEmpty() )
                *targets[ o ] = CUnrealMaterialSlot::Of( texture, channels[ p ][ o ], 1.0f );
        if ( !targets[ o ]->IsKnown() && !( texture = TextureOfName( resolved, ownNames[ o ] ) ).IsNULLOrEmpty() )
            *targets[ o ] = CUnrealMaterialSlot::Of( texture, 0, 1.0f );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the output is a channel of the texture times 'white' */
static bool
IsPlainChannel( const CUnrealMaterialSlot& slot, Int32 channel )
{GUCEF_TRACE;

    return slot.HasTexture() && channel == slot.GetChannel() && fabs( slot.GetBlack( 0 ) ) < 0.02f && slot.GetWhite( 0 ) >= 0.0f;
}

/*-------------------------------------------------------------------------*/

/** Records a texture for a slot: at the entry of its parameter, or one of its own when no parameter has it */
static void
RecordTexture( ASSETCONVERTER::CAssetMaterial& out, const CORE::CString& object, const char* slotName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = GUCEF_NULL;
    for ( UInt32 i=0; i<out.m_source.textures.GetNrOfDirectChildNodes() && GUCEF_NULL == entry; ++i )
        if ( out.m_source.textures.GetChildAtIndex( i )->GetAttributeValue( "object" ).AsString() == object )
            entry = out.m_source.textures.GetChildAtIndex( i );
    if ( GUCEF_NULL == entry )
    {
        const Int32 dot = object.HasChar( '.', false );
        entry = out.m_source.textures.AddChild( "sampled:" + ( dot >= 0 ? object.SubstrFromRange( (UInt32) dot + 1, object.Length() ) : object ), GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "object", object );
    }
    const CORE::CString before = entry->GetAttributeValue( "slot" ).AsString();
    entry->SetAttribute( "slot", before.IsNULLOrEmpty() ? CORE::CString( slotName ) : before + " and " + slotName );
}

/*-------------------------------------------------------------------------*/

/** One channel of a texture that CUnrealTextureConverter::AttachToMaterials() builds: a channel of a texture times 'scale' plus 'bias' */
static void
RecordChannel( CORE::CDataNode& entry, UInt32 target, const CORE::CString& object, Int32 channel, Float32 black, Float32 white )
{GUCEF_TRACE;

    CORE::CDataNode* channels = entry.FindOrAddChild( "channels", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* node = channels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "target", target );
    if ( !object.IsNULLOrEmpty() )
    {
        node->SetAttribute( "object", object );
        node->SetAttribute( "channel", channel < 0 ? 0 : (UInt32) channel );
        node->SetAttribute( "scale", white - black );
    }
    node->SetAttribute( "bias", object.IsNULLOrEmpty() ? white : black );
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode&
AddPackedEntry( ASSETCONVERTER::CAssetMaterial& out, const char* slotName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = out.m_source.textures.AddChild( CORE::CString( "packed:" ) + slotName, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "slot", CORE::CString( slotName ) );
    return *entry;
}

/*-------------------------------------------------------------------------*/

/** Says what a slot leaves out of what the graph does to the texture */
static void
ReportSlot( const CUnrealMaterialSlot& slot, const char* what, bool hasOffset, const CORE::CString& name, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !slot.HasTexture() )
        return;
    CORE::CString left;
    if ( !slot.IsLinear() )
        left = "it is not proportional to the texture";
    if ( hasOffset && ( slot.GetBlack( 0 ) > 0.02f || slot.GetBlack( 1 ) > 0.02f || slot.GetBlack( 2 ) > 0.02f ) )
        left += CORE::CString( left.IsNULLOrEmpty() ? "" : ", " ) + "it is not black where the texture is";
    if ( slot.HasOtherTextures() )
        left += CORE::CString( left.IsNULLOrEmpty() ? "" : ", " ) + "other textures change it";
    if ( !left.IsNULLOrEmpty() )
        report.AddApproximation( SourceName, name, CORE::CString( "the " ) + what + " of the material graph is the texture " + slot.GetTexture() + " times a factor here; in the source " + left );
}

/*-------------------------------------------------------------------------*/

/**
 *  The decal blend of a DecalBlendMode value and the properties of the surface the decal changes: the DBuffer variants name them, a
 *  translucent decal changes all, normal only the normal, a stain the base colour, an emissive decal the emission. An empty value is
 *  the default of the engine, translucent.
 */
static void
MapDecalBlend( const CORE::CString& mode, const CORE::CString& name, ASSETCONVERTER::CConversionReport& report, ASSETCONVERTER::CAssetMaterial& out )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetDecal Decal;
    typedef ASSETCONVERTER::CAssetMaterial Material;
    const UInt32 all = Decal::AFFECTS_BASECOLOUR | Decal::AFFECTS_NORMAL | Decal::AFFECTS_ROUGHNESS | Decal::AFFECTS_METALLIC | Decal::AFFECTS_OCCLUSION | Decal::AFFECTS_EMISSIVE;
    out.m_decalBlend = Material::DECALBLEND_TRANSLUCENT;
    out.m_decalAffects = all;
    if ( mode.IsNULLOrEmpty() || "DBM_Translucent" == mode )
        return;
    if ( "DBM_Stain" == mode )
    {
        out.m_decalBlend = Material::DECALBLEND_STAIN;
        out.m_decalAffects = Decal::AFFECTS_BASECOLOUR;
    }
    else
    if ( "DBM_Normal" == mode )
        out.m_decalAffects = Decal::AFFECTS_NORMAL;
    else
    if ( "DBM_Emissive" == mode || "DBM_DBuffer_Emissive" == mode )
    {
        out.m_decalBlend = Material::DECALBLEND_EMISSIVE;
        out.m_decalAffects = Decal::AFFECTS_EMISSIVE;
    }
    else
    if ( "DBM_AlphaComposite" == mode || "DBM_DBuffer_AlphaComposite" == mode )
    {
        out.m_decalBlend = Material::DECALBLEND_ALPHACOMPOSITE;
        out.m_decalAffects = Decal::AFFECTS_BASECOLOUR | Decal::AFFECTS_NORMAL | Decal::AFFECTS_ROUGHNESS;
    }
    else
    if ( "DBM_DBuffer_EmissiveAlphaComposite" == mode )
    {
        out.m_decalBlend = Material::DECALBLEND_ALPHACOMPOSITE;
        out.m_decalAffects = Decal::AFFECTS_BASECOLOUR | Decal::AFFECTS_EMISSIVE;
    }
    else
    if ( mode.HasSubstr( "DBM_DBuffer_" ) == 0 )
    {
        // Color, Normal and Roughness in the name, in any combination
        const CORE::CString parts = mode.SubstrFromRange( 12, mode.Length() );
        out.m_decalAffects = 0;
        if ( parts.HasSubstr( "Color" ) >= 0 ) out.m_decalAffects |= Decal::AFFECTS_BASECOLOUR;
        if ( parts.HasSubstr( "Normal" ) >= 0 ) out.m_decalAffects |= Decal::AFFECTS_NORMAL;
        if ( parts.HasSubstr( "Roughness" ) >= 0 ) out.m_decalAffects |= Decal::AFFECTS_ROUGHNESS;
        if ( 0 == out.m_decalAffects )
        {
            out.m_decalAffects = all;
            report.AddApproximation( SourceName, name, "the decal blend mode " + mode + " is not known: the decal is translucent and changes everything" );
        }
    }
    else
    if ( "DBM_AmbientOcclusion" == mode )
        out.m_decalAffects = Decal::AFFECTS_OCCLUSION;
    else
    {
        report.AddApproximation( SourceName, name, "the decal blend mode " + mode + " has no counterpart: the decal is translucent and changes everything" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialMapper::Map( const CUnrealResolvedMaterial& resolved, const CORE::CString& name, ASSETCONVERTER::CAssetMaterial& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out = ASSETCONVERTER::CAssetMaterial();
    out.m_name = name;
    out.m_metallicFactor = 0.0f;
    out.m_roughnessFactor = 0.5f;
    CConsumed consumed;
    CORE::CDataNode& properties = out.m_source.properties;
    out.m_source.shaderName = resolved.masterPath.IsNULLOrEmpty() ? CORE::CString( "Unreal/unknown" ) : "Unreal" + ( resolved.masterPath[ 0 ] == '/' ? resolved.masterPath : "/" + resolved.masterPath );
    properties.SetAttribute( "objectPath", resolved.chain.empty() ? name : resolved.chain[ 0 ] );
    if ( !resolved.blendMode.IsNULLOrEmpty() )
        properties.SetAttribute( "blendMode", resolved.blendMode );
    if ( !resolved.shadingModel.IsNULLOrEmpty() )
        properties.SetAttribute( "shadingModel", resolved.shadingModel );

    // the textures of the outputs; an unlit material and one that is added to the scene draw an effect (see below)
    const bool isEffect = "MSM_Unlit" == resolved.shadingModel || "BLEND_Additive" == resolved.blendMode || "BLEND_Modulate" == resolved.blendMode;
    CSlots slots;
    FindSlots( resolved, !isEffect, name, slots, report );

    // the base colour: what the graph makes of a white texel. Without the graph the tint is the factor; brightness and
    // saturation are baked into it when no texture carries the colour
    const bool baseColourTexture = slots.baseColour.HasTexture();
    if ( slots.isBaseColourRead )
    {
        for ( UInt32 i=0; i<3; ++i )
            out.m_baseColorFactor[ i ] = slots.baseColour.GetWhite( i ) < 0.0f ? 0.0f : slots.baseColour.GetWhite( i );
        out.m_baseColorFactor[ 3 ] = 1.0f;
        const CUnrealResolvedMaterial::TColourMap::const_iterator c = FindParameter( resolved.colours, BaseColourVectors );
        if ( c != resolved.colours.end() )
            consumed.Add( (*c).first );
        const CUnrealResolvedMaterial::TScalarMap::const_iterator brightness = FindParameter( resolved.scalars, BrightnessScalars );
        if ( brightness != resolved.scalars.end() )
            consumed.Add( (*brightness).first );
        const CUnrealResolvedMaterial::TScalarMap::const_iterator saturation = FindParameter( resolved.scalars, SaturationScalars );
        if ( saturation != resolved.scalars.end() )
            consumed.Add( (*saturation).first );
        ReportSlot( slots.baseColour, "base colour", true, name, report );
    }
    else
    {
        Float64 colour[ 3 ] = { 1.0, 1.0, 1.0 };
        CUnrealResolvedMaterial::TColourMap::const_iterator c = FindParameter( resolved.colours, BaseColourVectors );
        if ( c != resolved.colours.end() && baseColourTexture && 0.0 == (*c).second.r && 0.0 == (*c).second.g && 0.0 == (*c).second.b )
        {
            // a black tint next to a base colour texture is the default of the parameter (nothing stores it): a factor of black would
            // hide the texture, which no master material that offers the texture does; how the master uses the tint cannot be read
            report.AddApproximation( SourceName, name, "the tint " + (*c).first + " is black (the default of the parameter) next to the base colour texture: not used as the base colour factor, kept in the source material" );
        }
        else
        if ( c != resolved.colours.end() )
        {
            colour[ 0 ] = (*c).second.r; colour[ 1 ] = (*c).second.g; colour[ 2 ] = (*c).second.b;
            consumed.Add( (*c).first );
        }
        CUnrealResolvedMaterial::TScalarMap::const_iterator brightness = FindParameter( resolved.scalars, BrightnessScalars );
        CUnrealResolvedMaterial::TScalarMap::const_iterator saturation = FindParameter( resolved.scalars, SaturationScalars );
        if ( !baseColourTexture )
        {
            if ( brightness != resolved.scalars.end() )
            {
                for ( UInt32 i=0; i<3; ++i ) colour[ i ] *= (*brightness).second;
                consumed.Add( (*brightness).first );
            }
            if ( saturation != resolved.scalars.end() )
            {
                const Float64 grey = 0.2126 * colour[ 0 ] + 0.7152 * colour[ 1 ] + 0.0722 * colour[ 2 ];
                for ( UInt32 i=0; i<3; ++i ) colour[ i ] = grey + ( colour[ i ] - grey ) * (*saturation).second;
                consumed.Add( (*saturation).first );
            }
        }
        else
        if ( brightness != resolved.scalars.end() || saturation != resolved.scalars.end() )
            report.AddApproximation( SourceName, name, "the brightness and saturation of the base colour apply to the base colour texture: kept in the source material, not baked" );
        for ( UInt32 i=0; i<3; ++i )
            out.m_baseColorFactor[ i ] = (Float32) ( colour[ i ] < 0.0 ? 0.0 : colour[ i ] );
        out.m_baseColorFactor[ 3 ] = 1.0f;
    }

    // roughness and metallic: a texture has the factors 1 unless a parameter says otherwise
    if ( slots.roughness.HasTexture() )
        out.m_roughnessFactor = 1.0f;
    if ( slots.metallic.HasTexture() )
        out.m_metallicFactor = 1.0f;
    {
        CUnrealResolvedMaterial::TScalarMap::const_iterator roughness = FindParameter( resolved.scalars, RoughnessScalars );
        if ( roughness != resolved.scalars.end() )
        {
            out.m_roughnessFactor = (Float32) (*roughness).second;
            consumed.Add( (*roughness).first );
        }
        else
        {
            CUnrealResolvedMaterial::TScalarMap::const_iterator low = FindParameter( resolved.scalars, RoughnessMinScalars );
            CUnrealResolvedMaterial::TScalarMap::const_iterator high = FindParameter( resolved.scalars, RoughnessMaxScalars );
            if ( low != resolved.scalars.end() && high != resolved.scalars.end() )
            {
                // the roughness of the texture is remapped between the two: the middle is the best single value
                out.m_roughnessFactor = (Float32) ( ( (*low).second + (*high).second ) * 0.5 );
                consumed.Add( (*low).first );
                consumed.Add( (*high).first );
                if ( !slots.isRoughnessRead )
                    report.AddApproximation( SourceName, name, "the roughness is remapped between a minimum and a maximum in the material: the mean is used as factor" );
            }
        }
        CUnrealResolvedMaterial::TScalarMap::const_iterator metallic = FindParameter( resolved.scalars, MetallicScalars );
        if ( metallic != resolved.scalars.end() )
        {
            out.m_metallicFactor = (Float32) (*metallic).second;
            consumed.Add( (*metallic).first );
        }
        // a static switch that turns the metallic channel of the packed texture off
        CUnrealResolvedMaterial::TSwitchMap::const_iterator metalSwitch = FindParameter( resolved.switches, MetallicSwitches );
        if ( metalSwitch != resolved.switches.end() )
        {
            if ( !(*metalSwitch).second )
                out.m_metallicFactor = 0.0f;
            consumed.Add( (*metalSwitch).first );
        }
        if ( slots.isRoughnessRead )
            out.m_roughnessFactor = slots.roughness.GetWhite( 0 );
        if ( slots.isMetallicRead )
            out.m_metallicFactor = slots.metallic.GetWhite( 0 );
        out.m_roughnessFactor = out.m_roughnessFactor < 0.0f ? 0.0f : ( out.m_roughnessFactor > 1.0f ? 1.0f : out.m_roughnessFactor );
        out.m_metallicFactor = out.m_metallicFactor < 0.0f ? 0.0f : ( out.m_metallicFactor > 1.0f ? 1.0f : out.m_metallicFactor );
    }

    // strengths of the normal map and the occlusion, and the specular
    {
        CUnrealResolvedMaterial::TScalarMap::const_iterator normal = FindParameter( resolved.scalars, NormalStrengths );
        if ( normal != resolved.scalars.end() )
        {
            out.m_normalTexture.scale = (Float32) (*normal).second;
            consumed.Add( (*normal).first );
        }
        CUnrealResolvedMaterial::TScalarMap::const_iterator occlusion = FindParameter( resolved.scalars, OcclusionStrengths );
        if ( occlusion != resolved.scalars.end() )
        {
            out.m_occlusionTexture.scale = (Float32) (*occlusion).second;
            consumed.Add( (*occlusion).first );
        }
        if ( slots.isOcclusionRead && slots.occlusion.HasTexture() )
        {
            // how far the texture darkens: glTF takes 1 + strength * ( texel - 1 )
            const Float32 strength = slots.occlusion.GetWhite( 0 ) > 0.0f ? 1.0f - slots.occlusion.GetBlack( 0 ) / slots.occlusion.GetWhite( 0 ) : 1.0f;
            out.m_occlusionTexture.scale = strength < 0.0f ? 0.0f : ( strength > 1.0f ? 1.0f : strength );
        }
        CUnrealResolvedMaterial::TScalarMap::const_iterator specular = FindParameter( resolved.scalars, SpecularScalars );
        if ( specular != resolved.scalars.end() )
        {
            CORE::CDataNode* extension = out.m_extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT );
            extension->SetAttribute( "specularFactor", (Float32) (*specular).second );
            consumed.Add( (*specular).first );
        }
    }

    // emission
    {
        CUnrealResolvedMaterial::TColourMap::const_iterator emissive = FindParameter( resolved.colours, EmissiveVectors );
        if ( emissive != resolved.colours.end() )
        {
            out.m_emissiveFactor[ 0 ] = (Float32) (*emissive).second.r;
            out.m_emissiveFactor[ 1 ] = (Float32) (*emissive).second.g;
            out.m_emissiveFactor[ 2 ] = (Float32) (*emissive).second.b;
            consumed.Add( (*emissive).first );
        }
        CUnrealResolvedMaterial::TScalarMap::const_iterator intensity = FindParameter( resolved.scalars, EmissiveScalars );
        if ( intensity != resolved.scalars.end() )
        {
            out.m_emissiveStrength = (Float32) (*intensity).second;
            consumed.Add( (*intensity).first );
        }
        if ( slots.isEmissiveRead )
        {
            Float32 strongest = 1.0f;
            for ( UInt32 i=0; i<3; ++i )
                if ( slots.emissive.GetWhite( i ) > strongest )
                    strongest = slots.emissive.GetWhite( i );
            for ( UInt32 i=0; i<3; ++i )
                out.m_emissiveFactor[ i ] = slots.emissive.GetWhite( i ) < 0.0f ? 0.0f : slots.emissive.GetWhite( i ) / strongest;
            out.m_emissiveStrength = strongest;
            ReportSlot( slots.emissive, "emission", true, name, report );
        }
        else
        if ( slots.emissive.HasTexture() && emissive == resolved.colours.end() )
        {
            // the texture is the emission when no colour scales it
            for ( UInt32 i=0; i<3; ++i )
                out.m_emissiveFactor[ i ] = 1.0f;
        }
    }

    // the base properties: blend mode, mask clip value and two sidedness
    out.m_doubleSided = resolved.twoSided;
    if ( "BLEND_Masked" == resolved.blendMode )
    {
        out.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        out.m_alphaCutoff = (Float32) resolved.opacityMaskClipValue;
    }
    else
    if ( "BLEND_Translucent" == resolved.blendMode || "BLEND_AlphaComposite" == resolved.blendMode || "BLEND_AlphaHoldout" == resolved.blendMode )
        out.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    else
    if ( "BLEND_Additive" == resolved.blendMode || "BLEND_Modulate" == resolved.blendMode )
    {
        out.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        report.AddApproximation( SourceName, name, "the blend mode " + resolved.blendMode + " has no counterpart: the material is blended" );
    }
    else
        out.m_alphaMode = ASSETCONVERTER::ALPHAMODE_OPAQUE;
    // a decal material: the paint that is projected, its alpha is the Opacity output
    if ( "MD_DeferredDecal" == resolved.materialDomain )
    {
        out.m_domain = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL;
        out.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        MapDecalBlend( resolved.decalBlendMode, name, report, out );
    }
    if ( ASSETCONVERTER::ALPHAMODE_BLEND == out.m_alphaMode )
    {
        CUnrealResolvedMaterial::TScalarMap::const_iterator opacity = FindParameter( resolved.scalars, OpacityScalars );
        if ( opacity != resolved.scalars.end() )
        {
            out.m_baseColorFactor[ 3 ] = (Float32) (*opacity).second;
            consumed.Add( (*opacity).first );
        }
    }

    if ( slots.opacity.IsKnown() && ASSETCONVERTER::ALPHAMODE_OPAQUE != out.m_alphaMode )
        out.m_baseColorFactor[ 3 ] = slots.opacity.HasTexture() ? 1.0f : ( slots.opacity.GetWhite( 0 ) < 0.0f ? 0.0f : ( slots.opacity.GetWhite( 0 ) > 1.0f ? 1.0f : slots.opacity.GetWhite( 0 ) ) );

    // the shading model: unlit, else metal-roughness stands in for the others
    if ( "MSM_Unlit" == resolved.shadingModel )
        out.m_unlit = true;
    else
    if ( !resolved.shadingModel.IsNULLOrEmpty() && "MSM_DefaultLit" != resolved.shadingModel )
    {
        if ( "MSM_Cloth" == resolved.shadingModel )
        {
            UInt32 fuzz = 0;
            for ( CUnrealResolvedMaterial::TScalarMap::const_iterator i = resolved.scalars.begin(); i != resolved.scalars.end(); ++i )
                if ( Normalise( (*i).first ).HasSubstr( "fuzz" ) == 0 ) { consumed.Add( (*i).first ); ++fuzz; }
            for ( CUnrealResolvedMaterial::TColourMap::const_iterator i = resolved.colours.begin(); i != resolved.colours.end(); ++i )
                if ( Normalise( (*i).first ).HasSubstr( "fuzz" ) == 0 ) { consumed.Add( (*i).first ); ++fuzz; }
            report.AddApproximation( SourceName, name, "the shading model is cloth: metal-roughness is used, its " + CORE::UInt32ToString( fuzz ) + " fuzz parameters are kept in the source material" );
        }
        else
            report.AddApproximation( SourceName, name, "the shading model " + resolved.shadingModel + " has no counterpart: metal-roughness is used" );
    }

    // the textures: recorded with the slot they are meant for; CUnrealTextureConverter::AttachToMaterials() fills the slots
    UInt32 textureCount = 0;
    for ( CUnrealResolvedMaterial::TTextureMap::const_iterator t = resolved.textures.begin(); t != resolved.textures.end(); ++t )
    {
        if ( (*t).second.IsNULLOrEmpty() )
            continue;
        CORE::CDataNode* slot = out.m_source.textures.AddChild( (*t).first, GUCEF_DATATYPE_OBJECT );
        slot->SetAttribute( "object", (*t).second );
        consumed.Add( (*t).first );
        ++textureCount;
    }
    // the base colour with the opacity in its alpha channel
    if ( slots.opacity.IsKnown() && slots.opacity.HasTexture() && ASSETCONVERTER::ALPHAMODE_OPAQUE != out.m_alphaMode &&
         !( slots.opacity.GetTexture() == slots.baseColour.GetTexture() && slots.baseColour.GetChannel() < 0 && IsPlainChannel( slots.opacity, 3 ) && slots.opacity.GetWhite( 0 ) > 0.98f ) )
    {
        CORE::CDataNode& entry = AddPackedEntry( out, "baseColorTexture" );
        for ( UInt32 c=0; c<3; ++c )
            RecordChannel( entry, c, slots.baseColour.GetTexture(), slots.baseColour.GetChannel() < 0 ? (Int32) c : slots.baseColour.GetChannel(), 0.0f, 1.0f );
        RecordChannel( entry, 3, slots.opacity.GetTexture(), slots.opacity.GetChannel(), slots.opacity.GetBlack( 0 ), slots.opacity.GetWhite( 0 ) );
        ReportSlot( slots.opacity, "opacity", false, name, report );
    }
    else
    if ( baseColourTexture && slots.baseColour.GetChannel() >= 0 )
    {
        CORE::CDataNode& entry = AddPackedEntry( out, "baseColorTexture" );
        for ( UInt32 c=0; c<3; ++c )
            RecordChannel( entry, c, slots.baseColour.GetTexture(), slots.baseColour.GetChannel(), 0.0f, 1.0f );
    }
    else
    if ( baseColourTexture )
        RecordTexture( out, slots.baseColour.GetTexture(), "baseColorTexture" );
    if ( slots.normal.HasTexture() )
        RecordTexture( out, slots.normal.GetTexture(), "normalTexture" );
    if ( slots.emissive.HasTexture() && slots.emissive.GetChannel() >= 0 )
    {
        CORE::CDataNode& entry = AddPackedEntry( out, "emissiveTexture" );
        for ( UInt32 c=0; c<3; ++c )
            RecordChannel( entry, c, slots.emissive.GetTexture(), slots.emissive.GetChannel(), 0.0f, 1.0f );
    }
    else
    if ( slots.emissive.HasTexture() )
        RecordTexture( out, slots.emissive.GetTexture(), "emissiveTexture" );

    // roughness and metallic in the green and blue channel of one texture, as glTF has them, else a texture is built from their channels
    const bool plainRoughness = IsPlainChannel( slots.roughness, 1 );
    const bool plainMetallic = !slots.metallic.HasTexture() ? out.m_metallicFactor < 0.004f : IsPlainChannel( slots.metallic, 2 ) && slots.metallic.GetTexture() == slots.roughness.GetTexture();
    if ( plainRoughness && plainMetallic )
        RecordTexture( out, slots.roughness.GetTexture(), slots.occlusion.HasTexture() && 0 == slots.occlusion.GetChannel() && slots.occlusion.GetTexture() == slots.roughness.GetTexture() ?
                                                     "occlusionTexture and metallicRoughnessTexture" : "metallicRoughnessTexture" );
    else
    if ( slots.roughness.HasTexture() || slots.metallic.HasTexture() )
    {
        // the values go into the texture: a remapped or inverted roughness is exact, and a constant keeps its factor
        CORE::CDataNode& entry = AddPackedEntry( out, "metallicRoughnessTexture" );
        if ( slots.roughness.HasTexture() && ( slots.isRoughnessRead || 0 != slots.roughness.GetBlack( 0 ) ) )
        {
            RecordChannel( entry, 1, slots.roughness.GetTexture(), slots.roughness.GetChannel(), slots.roughness.GetBlack( 0 ), slots.roughness.GetWhite( 0 ) );
            out.m_roughnessFactor = 1.0f;
        }
        else
            RecordChannel( entry, 1, slots.roughness.GetTexture(), slots.roughness.GetChannel(), 0.0f, 1.0f );
        if ( slots.metallic.HasTexture() && slots.isMetallicRead )
        {
            RecordChannel( entry, 2, slots.metallic.GetTexture(), slots.metallic.GetChannel(), slots.metallic.GetBlack( 0 ), slots.metallic.GetWhite( 0 ) );
            out.m_metallicFactor = 1.0f;
        }
        else
            RecordChannel( entry, 2, slots.metallic.GetTexture(), slots.metallic.GetChannel(), 0.0f, 1.0f );
    }
    ReportSlot( slots.roughness, "roughness", false, name, report );
    ReportSlot( slots.metallic, "metallic", false, name, report );
    if ( slots.occlusion.HasTexture() && !( plainRoughness && plainMetallic && 0 == slots.occlusion.GetChannel() && slots.occlusion.GetTexture() == slots.roughness.GetTexture() ) )
    {
        if ( 0 == slots.occlusion.GetChannel() )
            RecordTexture( out, slots.occlusion.GetTexture(), "occlusionTexture" );
        else
            RecordChannel( AddPackedEntry( out, "occlusionTexture" ), 0, slots.occlusion.GetTexture(), slots.occlusion.GetChannel(), 0.0f, 1.0f );
    }

    // an effect material (unlit, or blended additive or translucent) without a base colour texture: the texture that most
    // likely carries the shape (not a noise, distortion, flow or normal map), of the parameters, else of the fixed samples.
    // A material that samples helper maps only makes its shape in the graph: it gets no base colour texture, so the
    // cooker draws its particles with a soft dot instead of a square of the helper map
    if ( !baseColourTexture && ( out.m_unlit || "BLEND_Additive" == resolved.blendMode || "BLEND_Translucent" == resolved.blendMode ) )
    {
        CORE::CString chosenName, chosenPath;
        bool chosenIsShape = false;
        const CUnrealResolvedMaterial::TTextureMap* sources[ 2 ] = { &resolved.textures, &resolved.sampledTextures };
        for ( UInt32 m=0; m<2 && !chosenIsShape; ++m )
            for ( CUnrealResolvedMaterial::TTextureMap::const_iterator t = sources[ m ]->begin(); t != sources[ m ]->end() && !chosenIsShape; ++t )
            {
                if ( (*t).second.IsNULLOrEmpty() || TEXTURENAME_UNKNOWN != TextureNameOf( (*t).first ) )
                    continue;
                const CORE::CString both = Normalise( (*t).first + " " + (*t).second );
                const bool helper = both.HasSubstr( "noise" ) >= 0 || both.HasSubstr( "distort" ) >= 0 || both.HasSubstr( "flow" ) >= 0 || both.HasSubstr( "normal" ) >= 0 || both.HasSubstr( "erosion" ) >= 0;
                if ( chosenPath.IsNULLOrEmpty() || !helper )
                {
                    chosenName = (*t).first;
                    chosenPath = (*t).second;
                    chosenIsShape = !helper;
                }
            }
        if ( !chosenPath.IsNULLOrEmpty() && !chosenIsShape )
        {
            report.AddApproximation( SourceName, name, "the effect material samples only textures that look like helper maps (" + chosenName +
                                     "): its shape comes from the material graph, which is not read; it gets no base colour texture" );
        }
        else
        if ( !chosenPath.IsNULLOrEmpty() )
        {
            CORE::CDataNode* slot = out.m_source.textures.FindChild( chosenName );
            if ( GUCEF_NULL == slot )
            {
                slot = out.m_source.textures.AddChild( chosenName, GUCEF_DATATYPE_OBJECT );
                slot->SetAttribute( "object", chosenPath );
                ++textureCount;
            }
            slot->SetAttribute( "slot", CORE::CString( "baseColorTexture" ) );
            report.AddApproximation( SourceName, name, "the effect material draws the texture " + chosenName + " (" + chosenPath + ") as its base colour; how the material graph combines its textures is not read" );
        }
    }
    if ( textureCount > 0 )
        report.AddApproximation( SourceName, name, CORE::UInt32ToString( textureCount ) + " texture parameters are recorded with the slot they are meant for; the importer puts the textures it can read in those slots (engine textures and textures that are not in the pack stay empty)" );

    // the textures that have no place in the material
    if ( !isEffect )
    {
        CORE::CString::StringSet used;
        const CUnrealMaterialSlot* const all[ 7 ] = { &slots.baseColour, &slots.normal, &slots.emissive, &slots.roughness, &slots.metallic, &slots.occlusion, &slots.opacity };
        for ( UInt32 i=0; i<7; ++i )
            if ( all[ i ]->HasTexture() )
                used.insert( all[ i ]->GetTexture() );
        CORE::CString unused;
        for ( UInt32 i=0; i<out.m_source.textures.GetNrOfDirectChildNodes(); ++i )
        {
            const CORE::CDataNode* entry = out.m_source.textures.GetChildAtIndex( i );
            const CORE::CString object = entry->GetAttributeValue( "object" ).AsString();
            if ( !object.IsNULLOrEmpty() && entry->GetAttributeValue( "slot" ).AsString().IsNULLOrEmpty() && used.find( object ) == used.end() )
                unused += ( unused.IsNULLOrEmpty() ? "" : ", " ) + entry->GetName();
        }
        if ( !unused.IsNULLOrEmpty() )
            report.AddApproximation( SourceName, name, "the textures of these parameters have no slot in the metal-roughness material and are kept in the source material: " + unused );
    }

    // everything no rule used goes to the source material, and one report entry names it
    CORE::CString unmapped;
    UInt32 unmappedCount = 0;
    for ( CUnrealResolvedMaterial::TScalarMap::const_iterator i = resolved.scalars.begin(); i != resolved.scalars.end(); ++i )
    {
        if ( consumed.Has( (*i).first ) )
            continue;
        properties.SetAttribute( (*i).first, (Float32) (*i).second );
        if ( unmappedCount++ < 40 ) unmapped += ( unmapped.IsNULLOrEmpty() ? "" : ", " ) + (*i).first;
    }
    for ( CUnrealResolvedMaterial::TColourMap::const_iterator i = resolved.colours.begin(); i != resolved.colours.end(); ++i )
    {
        if ( consumed.Has( (*i).first ) )
            continue;
        CORE::CDataNode::TVariantVector values;
        values.push_back( CORE::CVariant( (Float32) (*i).second.r ) );
        values.push_back( CORE::CVariant( (Float32) (*i).second.g ) );
        values.push_back( CORE::CVariant( (Float32) (*i).second.b ) );
        values.push_back( CORE::CVariant( (Float32) (*i).second.a ) );
        properties.SetValuesOfChildByName( (*i).first, values );
        if ( unmappedCount++ < 40 ) unmapped += ( unmapped.IsNULLOrEmpty() ? "" : ", " ) + (*i).first;
    }
    for ( CUnrealResolvedMaterial::TSwitchMap::const_iterator i = resolved.switches.begin(); i != resolved.switches.end(); ++i )
    {
        if ( consumed.Has( (*i).first ) )
            continue;
        properties.SetAttribute( (*i).first, (*i).second );
        if ( unmappedCount++ < 40 ) unmapped += ( unmapped.IsNULLOrEmpty() ? "" : ", " ) + (*i).first;
    }
    if ( unmappedCount > 0 )
        report.AddApproximation( SourceName, name, CORE::UInt32ToString( unmappedCount ) + " parameters have no counterpart in the metal-roughness material and are kept in the source material: " + unmapped + ( unmappedCount > 40 ? ", ..." : "" ) );
    for ( size_t p=0; p<resolved.problems.size(); ++p )
        report.AddWarning( SourceName, name, resolved.problems[ p ] );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
