/*
 *  The surface that the test applications of the asset cookers measure the textures of reduced levels on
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

#ifndef GUCEF_ASSETCOOKER_TESTAPP_TESTLEVELSURFACE_H
#define GUCEF_ASSETCOOKER_TESTAPP_TESTLEVELSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreVector3.h"

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A curved surface of quads whose place, normal, bone weight and texture are known everywhere: a sheet, or a ring that closes on
 *  itself. In pieces, every quad has a cell of its own in the texture: neighbours are far from each other in it, and every third is mirrored
 */
class CTestLevelSurface
{
    public:

    typedef GUCEF::vector< GUCEF::Float32 > TFloatVector;
    typedef GUCEF::vector< GUCEF::UInt32 > TUInt32Vector;

    static const GUCEF::UInt32 QuadCount = 40;      /**< the quads along a side */
    static const GUCEF::UInt32 LevelCount = 2;      /**< the levels of AddLevelRules() */

    /** How far the places that a level shows are from where it shows them */
    class CMeasure
    {
        public:

        CMeasure( void );

        GUCEF::UInt32 triangles;
        GUCEF::Float32 mean;
        GUCEF::Float32 most;
    };

    CTestLevelSurface( bool isRing, bool isInPieces );

    /** The place at the coordinates (0 to 1) along the surface */
    Ogre::Vector3 GetPlace( GUCEF::Float32 s, GUCEF::Float32 t ) const;

    /** How far along the second coordinate a place is: the weight of the second bone */
    GUCEF::Float32 GetWeight( const Ogre::Vector3& place ) const;

    /** The direction in which the first coordinate grows */
    Ogre::Vector3 GetAlong( GUCEF::Float32 s, GUCEF::Float32 t ) const;

    Ogre::Vector3 GetNormal( GUCEF::Float32 s, GUCEF::Float32 t ) const;

    /** The coordinates along the surface of what the texture shows at 'u' and 'v'; whether it is mirrored there */
    bool GetShown( GUCEF::Float32 u, GUCEF::Float32 v, GUCEF::Float32& s, GUCEF::Float32& t ) const;

    /** The surface as a submesh: four vertices per quad in pieces, else one per place and texture coordinate */
    void Make( GUCEF::ASSETCONVERTER::CAssetSubMesh& subMesh ) const;

    /**
     *  A chain of the bones J0 and J1 and the node Body with the mesh RibbonMesh: the surface in the material Bumpy with a normal texture.
     *  It is the skin of the bones, or has the morph target Bend that moves a vertex up by one plus its x
     */
    void MakeScene( bool isSkinned, const GUCEF::CORE::CString& normalTexturePath, GUCEF::ASSETCONVERTER::CAssetScene& scene ) const;

    /** Gives the "lod" rules a level without a half and one without three quarters of the vertices */
    static void AddLevelRules( GUCEF::CORE::CDataNode& rules );

    /** The distance on the surface between points of the triangles and the places whose texture they show; three floats per position, two per coordinate */
    CMeasure Measure( const TUInt32Vector& indices, const TFloatVector& positions, const TFloatVector& uvs ) const;

    /** Whether a vertex has the normal, the tangent frame (four floats) and the weight of the second bone of the place that it is at; logged when not */
    bool IsVertexOf( const Ogre::Vector3& place, const Ogre::Vector3& normal, const GUCEF::Float32* tangent, const GUCEF::Float32* uv, GUCEF::Float32 weight ) const;

    private:

    static GUCEF::UInt32 GetCell( GUCEF::UInt32 quad );
    static bool IsMirrored( GUCEF::UInt32 quad );
    static GUCEF::UInt32 GetIndex( GUCEF::Float32 value );

    /** The texture coordinates of a place of a quad */
    void GetUv( GUCEF::UInt32 quad, GUCEF::Float32 s, GUCEF::Float32 t, GUCEF::Float32& u, GUCEF::Float32& v ) const;

    void AddVertex( GUCEF::ASSETCONVERTER::CAssetSubMesh& subMesh, GUCEF::UInt32 quad, GUCEF::Float32 s, GUCEF::Float32 t ) const;

    bool m_isRing;
    bool m_isInPieces;
    TUInt32Vector m_quadOfCell;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_TESTAPP_TESTLEVELSURFACE_H ? */
