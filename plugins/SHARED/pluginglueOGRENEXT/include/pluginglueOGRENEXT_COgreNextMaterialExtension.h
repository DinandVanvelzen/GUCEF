/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsCommon.h>

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What GUCEF adds to one datablock: properties and pieces for the shaders of the objects that are drawn with it. Set it with
 *  COgreNextHlmsPbs::SetMaterialExtension(). Datablocks with equal extensions share their shaders.
 *
 *  A piece is inserted by a hook of the library of GUCEF (GucefHooks_piece_all.any), so its name is that of a hook, for
 *  example "GucefMaterial_ps_posMaterialLoad". The macro language works in it as far as @insertpiece and @value: the text of a
 *  datablock is inserted after @property and @foreach are done.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextMaterialExtension
{
    public:

    enum EPass
    {
        PASS_COLOUR = 1,    /**< the passes that draw the surface, a depth prepass included */
        PASS_CASTER = 2,    /**< the shadow maps */
        PASS_ALL = 3
    };

    COgreNextMaterialExtension( void );

    COgreNextMaterialExtension( const COgreNextMaterialExtension& src );

    ~COgreNextMaterialExtension();

    COgreNextMaterialExtension& operator=( const COgreNextMaterialExtension& src );

    /** Sets a property of the shaders in some passes; the others keep their value. Names of GUCEF start with "gucef_" */
    void SetProperty( const CORE::CString& name, Int32 value, UInt32 passes = PASS_ALL );

    /** The value of a property in the passes 'passes', 0 without it */
    Int32 GetProperty( const CORE::CString& name, UInt32 passes = PASS_COLOUR ) const;

    /** Sets the text of a piece for one shader stage (Ogre::VertexShader or Ogre::PixelShader); an empty text removes it. The passes that are not in 'passes' keep theirs */
    void SetPiece( UInt32 shaderStage, const CORE::CString& name, const CORE::CString& text, UInt32 passes = PASS_ALL );

    /** Whether the shaders read the object data (COgreNextObjectData): GucefObjectData0 to GucefObjectData3 are there then */
    void SetUsesObjectData( bool isUsed );

    bool GetUsesObjectData( void ) const;

    /** A box in the space of the mesh with a linear colour that stands for the surface where the shaders do not run, as in the voxels of COgreNextIndirectLight */
    void SetBody( const Ogre::Vector3& centre, const Ogre::Vector3& halfSize, const Ogre::ColourValue& colour );

    /** False without a body */
    bool GetBody( Ogre::Vector3& centre, Ogre::Vector3& halfSize, Ogre::ColourValue& colour ) const;

    bool IsEmpty( void ) const;

    void Clear( void );

    /** Adds the properties of a pass (PASS_COLOUR or PASS_CASTER) to those of a renderable */
    void AddProperties( Ogre::HlmsPropertyVec& properties, UInt32 pass ) const;

    /** Adds the pieces of a pass; 'pieces' has a map for each shader stage */
    void AddPieces( Ogre::PiecesMap* pieces, UInt32 pass ) const;

    private:

    /** A row of the list of properties: plain data */
    class SProperty
    {
        public:

        Ogre::IdString name;
        Int32 value;
        UInt32 passes;
    };

    /** A row of the list of pieces: plain data */
    class SPiece
    {
        public:

        Ogre::IdString name;
        CORE::CString text;
        UInt32 shaderStage;
        UInt32 passes;
    };

    typedef GUCEF::vector< SProperty >  TPropertyVector;
    typedef GUCEF::vector< SPiece >     TPieceVector;

    TPropertyVector m_properties;
    TPieceVector m_pieces;
    bool m_usesObjectData;
    bool m_hasBody;
    Ogre::Vector3 m_bodyCentre;
    Ogre::Vector3 m_bodyHalfSize;
    Ogre::ColourValue m_bodyColour;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */
