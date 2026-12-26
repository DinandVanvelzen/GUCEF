/*
 *  assetcookerOGRECOMMON: the generated levels of detail that a source describes, as reductions of a mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CLodReductionPlan;

/*-------------------------------------------------------------------------*/

/** A mesh of an engine whose mesh LOD generator makes the levels of a CLodReductionPlan */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CIReducibleMesh
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CIReducibleMesh( void );

    virtual ~CIReducibleMesh();

    /** Generates the levels of the plan in the place of those the mesh has; false when the generator refuses them */
    virtual bool GenerateLevels( const CLodReductionPlan& plan ) = 0;

    /** The strategy values of the levels of the mesh, from level 1 */
    virtual void GetStrategyValues( TFloatVector& values ) const = 0;

    /**
     *  The surface of a level (0 is the mesh itself): the positions that its triangles use, 3 floats each, and its triangles.
     *  False when the level has none
     */
    virtual bool CollectLevel( UInt32 level, TFloatVector& positions, TUInt32Vector& indices ) const = 0;

    /** Whether the reduction can weigh as CLodReductionLevel::GetWeights() says; false by default: the generators of the engines cannot */
    virtual bool UsesWeights( void ) const;

    private:

    CIReducibleMesh( const CIReducibleMesh& src );              /**< not implemented */
    CIReducibleMesh& operator=( const CIReducibleMesh& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H ? */
