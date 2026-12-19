/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CIENVQUERYWORLD_H
#define GUCEF_BEHAVETREE_CIENVQUERYWORLD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYITEM_H
#include "gucefBEHAVETREE_CEnvQueryItem.h"
#define GUCEF_BEHAVETREE_CENVQUERYITEM_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYITEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an environment query needs of the world of the game. The game implements it.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CIEnvQueryWorld
{
    public:

    CIEnvQueryWorld( void ) {}

    virtual ~CIEnvQueryWorld() {}

    /**
     *  @param parameters the parameters of the trace test
     *  @return true when nothing is in the way between the two locations
     */
    virtual bool Trace( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to, const CORE::CDataNode& parameters ) const = 0;

    /** @return true when there is a path from the first to the second location */
    virtual bool PathExists( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to ) const = 0;

    /** @return false when there is no path from the first to the second location, the length of the path otherwise */
    virtual bool PathLength( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to, Float32& length ) const = 0;

    /** Adds an item for every object of the class and its descendants, with the location of the object */
    virtual bool GetObjectsOfClass( const CString& className, TEnvQueryItemVector& items ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CIENVQUERYWORLD_H ? */
