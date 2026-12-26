/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef TESTPACKSHOTS_H
#define TESTPACKSHOTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

namespace Ogre
{
class Image2;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackLogListener;
class CPackStage;

/**
 *  Draws the pictures and decodes the sounds that a list names, from the pack that is mounted:
 *
 *  { "pictures": [ { "name": "crate", "width": 960, "height": 640, "yaw": 30, "pitch": 20, "fill": 1, "differsFrom": "other",
 *        "objects": [ see CPackObject::Create() ],
 *        "ground": { "colour": "a.dds", "normal": "b.dds", "mask": "c.dds", "size": 40, "tiles": 10, "y": 0 },
 *        "quads": [ { "texture": "d.dds", "columns": 8, "rows": 8, "frame": 10, "x": 0, "y": 0, "z": 0, "size": 1, "blend": true } ] } ],
 *    "sounds": [ { "name": "boom", "file": "e.ogg" } ] }
 *
 *  The camera fits the objects, or the quads when there are no objects. A picture is good when everything in it was loaded, no message of OgreNext
 *  is critical and it differs from the empty stage and from the picture that "differsFrom" names.
 */
class CPackShots
{
    public:

    /** 'folder' on the disk takes the pictures as "<name>.ppm"; empty for none */
    explicit CPackShots( const GUCEF::CORE::CString& folder );

    ~CPackShots();

    /** 'results' gets a child per picture and sound, with "isGood" and what was loaded; false when one is not good */
    bool Run( const GUCEF::CORE::CDataNode& list, GUCEF::CORE::CDataNode& results );

    private:

    typedef GUCEF::map< GUCEF::CORE::CString, Ogre::Image2* > TImageMap;

    CPackShots( const CPackShots& src );                /**< not implemented */
    CPackShots& operator=( const CPackShots& src );     /**< not implemented */

    bool DrawPicture( const GUCEF::CORE::CDataNode& shot, CPackLogListener& log, GUCEF::CORE::CDataNode& result );
    void AddGround( CPackStage& stage, const GUCEF::CORE::CDataNode& ground, const GUCEF::CORE::CString& name );
    /** A plane with a material of its own that lights fall on */
    void AddLitPlane( CPackStage& stage, const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& colour, const GUCEF::CORE::CString& normal, const Ogre::Vector3& facing, const Ogre::Vector3& up,
                      GUCEF::Float32 size, GUCEF::Float32 tiles, const Ogre::Vector3& position );
    void AddQuad( CPackStage& stage, const GUCEF::CORE::CDataNode& quad, const GUCEF::CORE::CString& name );
    bool DecodeSound( const GUCEF::CORE::CDataNode& sound, GUCEF::CORE::CDataNode& result );

    GUCEF::CORE::CString m_folder;
    TImageMap m_pictures;       /**< owned, by the name of the shot */
};

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKSHOTS_H ? */
