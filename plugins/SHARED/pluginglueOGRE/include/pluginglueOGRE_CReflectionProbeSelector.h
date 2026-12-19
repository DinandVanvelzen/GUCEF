/*
 *  pluginglueOGRE: Picks the baked reflection probes that light an object and their blend weights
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CREFLECTIONPROBESELECTOR_H
#define GUCEF_PLUGINGLUE_OGRE_CREFLECTIONPROBESELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Picks up to two baked reflection probes for a point (the centre of the bounds of an object) and the weight of each,
 *  in the world frame. The probes are ordered as the source engine orders them, then blended front to back: the first
 *  gets its influence a1, the second ( 1 - a1 ) a2; what is left (1 - the sum) is the share of the sky reflection.
 *
 *  - ORDER_UNITY: the higher priority (importance) first, at equal priority the larger influence at the point.
 *  - ORDER_UNREAL: the smaller influence radius first (a box counts with the length of its half extents).
 *  Influence: a box is 1 deeper than its blend distance inside every face and falls off linearly to 0 at the faces (no
 *  blend distance: 1 inside); a sphere with a blend distance the same towards its radius, a sphere without the radial
 *  attenuation of Unreal, 1 - smoothstep( saturate( 2.5 d / r - 1.5 ) ).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CReflectionProbeSelector
{
    public:

    enum EOrder
    {
        ORDER_UNITY = 0     ,
        ORDER_UNREAL
    };

    /** A probe in the world frame */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CProbe
    {
        public:

        Float32 centre[ 3 ];            /**< the centre of the influence volume */
        Float32 rotation[ 9 ];          /**< row major, the local axes of the box to the world */
        bool isBox;
        Float32 radius;                 /**< sphere */
        Float32 halfExtents[ 3 ];       /**< box, along the local axes */
        Float32 blend;                  /**< the depth of the fall off inside the volume; 0: none */
        Int32 priority;

        CProbe( void );
    };
    typedef GUCEF::vector< CProbe > TProbeVector;

    CReflectionProbeSelector( void );

    void SetOrder( EOrder order );

    EOrder GetOrder( void ) const;

    void Clear( void );

    /** Adds a probe; returns its index */
    UInt32 AddProbe( const CProbe& probe );

    UInt32 GetProbeCount( void ) const;

    const CProbe& GetProbe( UInt32 index ) const;

    /** The influence of a probe at 'point': 0 outside, up to 1 inside */
    static Float32 GetInfluence( const CProbe& probe, const Float32 point[ 3 ] );

    /**
     *  The probes for 'point' in their order and their weights; returns how many (0, 1 or 2). Entries that are not used
     *  get index -1 and weight 0.
     */
    UInt32 Select( const Float32 point[ 3 ], Int32 indices[ 2 ], Float32 weights[ 2 ] ) const;

    private:

    bool IsBefore( UInt32 a, Float32 influenceA, UInt32 b, Float32 influenceB ) const;

    TProbeVector m_probes;
    EOrder m_order;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CREFLECTIONPROBESELECTOR_H ? */
