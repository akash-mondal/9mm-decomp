// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSceneCollisionManager.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/CEmptySceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/SAllocator.h"
#include "glitch/scene/SViewFrustum.h"
#include <cfloat>
#include "functions.h"
#include "globals.h"

namespace glitch { namespace scene {

bool CSceneCollisionManager::getLowestRoot(float a, float b, float c, float maxR, float *root)
{
	// check if solution exists
	float determinant = b*b - 4.0f*a*c;

	// if determinant is negative, no solution
	if (determinant < 0.0f) return false;

	// calculate two roots: (if det==0 then x1==x2
	// but lets disregard that slight optimization)
	// burningwater: sqrt( 0) is an illegal operation.... smth should be done...

	float sqrtD = (float)sqrt(determinant);

	float r1 = (-b - sqrtD) / (2*a);
	float r2 = (-b + sqrtD) / (2*a);

	// sort so x1 <= x2
	if (r1 > r2) { float tmp=r2; r2=r1; r1=tmp; }

	// get lowest root
	if (r1 > 0 && r1 < maxR)
	{
		*root = r1;
		return true;
	}

	// its possible that we want x2, this can happen if x1 < 0
	if (r2 > 0 && r2 < maxR)
	{
		*root = r2;
		return true;
	}

	return false;
}

glitch::core::vector3df CSceneCollisionManager::getCollisionResultPosition(glitch::scene::ITriangleSelector *selector, const glitch::core::vector3df &position, const glitch::core::vector3df &radius, const glitch::core::vector3df &direction, glitch::core::triangle3df &triout, bool &outFalling, float slidingSpeed, const glitch::core::vector3df &gravity)
{
	if (!selector || radius.X == 0.0f || radius.Y == 0.0f || radius.Z == 0.0f)
		return position;

	return collideEllipsoidWithWorld(selector, position,
		radius, direction, slidingSpeed, gravity, triout, outFalling);
}

glitch::core::vector3df CSceneCollisionManager::collideEllipsoidWithWorld(glitch::scene::ITriangleSelector *selector, const glitch::core::vector3df &position, const glitch::core::vector3df &radius, const glitch::core::vector3df &velocity, float slidingSpeed, const glitch::core::vector3df &gravity, glitch::core::triangle3df &triout, bool &outFalling)
{
	if (!selector || radius.X == 0.0f || radius.Y == 0.0f || radius.Z == 0.0f)
		return position;

	// This code is based on the paper "Improved Collision detection and Response"
	// by Kasper Fauerby, but some parts are modified.

	SCollisionData colData;
	colData.m_unk_18 = position;
	colData.m_unk_C = velocity;
	colData.m_unk_0 = radius;
	colData.m_unk_4C = FLT_MAX;
	colData.m_unk_88 = selector;
	colData.m_unk_84 = slidingSpeed;
	colData.m_unk_80 = 0;

	core::vector3df eSpacePosition = colData.m_unk_18 / colData.m_unk_0;
	core::vector3df eSpaceVelocity = colData.m_unk_C / colData.m_unk_0;

	// iterate until we have our final position

	core::vector3df finalPos = collideWithWorld(
		0, colData, eSpacePosition, eSpaceVelocity);

	outFalling = false;

	// add gravity

	if (gravity.X != 0.0f || gravity.Y != 0.0f || gravity.Z != 0.0f)
	{
		colData.m_unk_18 = finalPos * colData.m_unk_0;
		colData.m_unk_C = gravity;
		colData.m_unk_80 = 0;

		eSpaceVelocity = gravity/colData.m_unk_0;

		finalPos = collideWithWorld(0, colData,
			finalPos, eSpaceVelocity);

		outFalling = (colData.m_unk_80 == 0);
	}

	if (colData.m_unk_80)
	{
		triout = colData.m_unk_5C;
		triout.pointA *= colData.m_unk_0;
		triout.pointB *= colData.m_unk_0;
		triout.pointC *= colData.m_unk_0;
	}

	finalPos *= colData.m_unk_0;
	return finalPos;
}

glitch::core::vector3df CSceneCollisionManager::collideWithWorld(int recursionDepth, glitch::scene::CSceneCollisionManager::SCollisionData &colData, glitch::core::vector3df pos, glitch::core::vector3df vel)
{
	float veryCloseDistance = colData.m_unk_84;

	if (recursionDepth > 5)
		return pos;

	colData.m_unk_24 = vel;
	colData.m_unk_30 = vel;
	colData.m_unk_30.normalize();
	colData.m_unk_3C = pos;
	colData.m_unk_48 = false;
	colData.m_unk_4C = FLT_MAX;

	//------------------ collide with world

	// get all triangles with which we might collide
	core::aabbox3d<float> box(colData.m_unk_18);
	box.addInternalPoint(colData.m_unk_18 + colData.m_unk_C);
	box.MinEdge -= colData.m_unk_0;
	box.MaxEdge += colData.m_unk_0;

	int totalTriangleCnt = colData.m_unk_88->getTriangleCount();
	m_unk_10.resize(totalTriangleCnt);

	core::matrix4 scaleMatrix;
	scaleMatrix.setScale(
		core::vector3df(1.0f / colData.m_unk_0.X, 
						1.0f / colData.m_unk_0.Y,
						1.0f / colData.m_unk_0.Z)
					);

	int triangleCnt = 0;
	colData.m_unk_88->getTriangles((&m_unk_10[0]), totalTriangleCnt, triangleCnt, box, &scaleMatrix);
	//colData.selector->getTriangles((&Triangles[0]), totalTriangleCnt, triangleCnt, &scaleMatrix);

	for (int i=0; i<triangleCnt; ++i)
		testTriangleIntersection(&colData, m_unk_10[i]);

	//---------------- end collide with world

	if (!colData.m_unk_48)
		return pos + vel;

	// original destination point
	core::vector3df destinationPoint = pos + vel;
	core::vector3df newBasePoint = pos;

	// only update if we are not already very close
	// and if so only move very close to intersection, not to the
	// exact point
	if (colData.m_unk_4C >= veryCloseDistance)
	{
		core::vector3df v = vel;
		v.setLength( colData.m_unk_4C - veryCloseDistance );
		newBasePoint = colData.m_unk_3C + v;

		v.normalize();
		colData.m_unk_50 -= (v * veryCloseDistance);
	}

	// calculate sliding plane

	core::vector3df slidePlaneOrigin = colData.m_unk_50;
	core::vector3df slidePlaneNormal = newBasePoint - colData.m_unk_50;
	slidePlaneNormal.normalize();
	core::plane3d<float> slidingPlane(slidePlaneOrigin, slidePlaneNormal);

	core::vector3df newDestinationPoint =
		destinationPoint -
		(slidePlaneNormal * slidingPlane.getDistanceTo(destinationPoint));

	// generate slide vector

	core::vector3df newVelocityVector = newDestinationPoint -
		colData.m_unk_50;

	if (newVelocityVector.getLength() < veryCloseDistance)
		return newBasePoint;

	return collideWithWorld(recursionDepth+1, colData,
		newBasePoint, newVelocityVector);
}

CSceneCollisionManager::CSceneCollisionManager(glitch::scene::CSceneManager *smanager, glitch::video::IVideoDriver *driver)
: m_sceneManager(smanager), m_videoDriver(driver)
{

	if (m_videoDriver)
		m_videoDriver->grab();
}

glitch::core::position2d<int> CSceneCollisionManager::getScreenCoordinatesFrom3DPosition(glitch::core::vector3df pos3d, glitch::scene::ICameraSceneNode *camera)
{
	if (!m_sceneManager || !m_videoDriver)
		return core::position2d<int>(-1000,-1000);

	if (!camera)
		camera = m_sceneManager->m_cameraSceneNode;

	if (!camera)
		return core::position2d<int>(-1000,-1000);

	const core::recti& viewPort = m_videoDriver->m_unk_A0.back()->m_unk_1C;
	core::dimension2d<int> dim(viewPort.getWidth(), viewPort.getHeight());

	dim.Width /= 2;
	dim.Height /= 2;

	core::matrix4 trans = camera->getProjectionMatrix();
	trans *= camera->getViewMatrix();

	float transformedPos[4] = { pos3d.X, pos3d.Y, pos3d.Z, 1.0f };

	trans.multiplyWith1x4Matrix(transformedPos);

	if (transformedPos[3] < 0)
		return core::position2d<int>(-10000,-10000);

	const float zDiv = transformedPos[3] == 0.0f ? 1.0f :
		core::reciprocal(transformedPos[3]);

	return core::position2d<int>(
			core::round32(dim.Width * transformedPos[0] * zDiv) + dim.Width,
			dim.Height - core::round32(dim.Height * (transformedPos[1] * zDiv)));
}

glitch::core::line3df CSceneCollisionManager::getRayFromScreenCoordinates(glitch::core::position2d<int> pos, glitch::scene::ICameraSceneNode *camera)
{
	core::line3d<float> ln(0,0,0,0,0,0);

	if (!m_sceneManager)
		return ln;

	if (!camera)
		camera = m_sceneManager->m_cameraSceneNode;

	if (!camera)
		return ln;

	const scene::SViewFrustum& f = camera->getViewFrustum();

	core::vector3df farLeftUp = f.getFarLeftUp();
	core::vector3df lefttoright = f.getFarRightUp() - farLeftUp;
	core::vector3df uptodown = f.getFarLeftDown() - farLeftUp;

	const core::dimension2d<int>& screenSize = m_videoDriver->m_unk_A0.back()->m_unk_C;

	float ratioX = pos.X / (float)screenSize.Width;
	float ratioY = pos.Y / (float)screenSize.Height;

	if (camera->isOrthogonal())
		ln.start = f.m_unk_0 + (lefttoright * (ratioX-0.5f)) + (uptodown * (ratioY-0.5f));
	else
		ln.start = f.m_unk_0;

	ln.end = farLeftUp + (lefttoright * ratioX) + (uptodown * ratioY);

	return ln;
}

void CSceneCollisionManager::testTriangleIntersection(glitch::scene::CSceneCollisionManager::SCollisionData *colData, const glitch::core::triangle3df &triangle)
{
	const core::plane3d<float> trianglePlane = triangle.getPlane();

	// only check front facing polygons
	if ( !trianglePlane.isFrontFacing(colData->m_unk_30) )
		return;

	// get interval of plane intersection

	float t1, t0;
	bool embeddedInPlane = false;

	// calculate signed distance from sphere position to triangle plane
	float signedDistToTrianglePlane = trianglePlane.getDistanceTo(
		colData->m_unk_3C);

	float normalDotVelocity =
		trianglePlane.Normal.dotProduct(colData->m_unk_24);

	if ( core::iszero ( normalDotVelocity ) )
	{
		// sphere is traveling parallel to plane

		if (__builtin_fabsf(signedDistToTrianglePlane) >= 1.0f)
			return; // no collision possible
		else
		{
			// sphere is embedded in plane
			embeddedInPlane = true;
			t0 = 0.0;
			t1 = 1.0;
		}
	}
	else
	{
		normalDotVelocity = core::reciprocal ( normalDotVelocity );

		// N.D is not 0. Calculate intersection interval
		t0 = (-1.f - signedDistToTrianglePlane) * normalDotVelocity;
		t1 = (1.f - signedDistToTrianglePlane) * normalDotVelocity;

		// Swap so t0 < t1
		if (t0 > t1) { float tmp = t1; t1 = t0; t0 = tmp;	}

		// check if at least one value is within the range
		if (t0 > 1.0f || t1 < 0.0f)
			return; // both t values are outside 1 and 0, no collision possible

		// clamp to 0 and 1
		t0 = core::clamp ( t0, 0.f, 1.f );
		t1 = core::clamp ( t1, 0.f, 1.f );
	}

	// at this point we have t0 and t1, if there is any intersection, it
	// is between this interval
	core::vector3df collisionPoint;
	bool foundCollision = false;
	float t = 1.0f;

	// first check the easy case: Collision within the triangle;
	// if this happens, it must be at t0 and this is when the sphere
	// rests on the front side of the triangle plane. This can only happen
	// if the sphere is not embedded in the triangle plane.

	if (!embeddedInPlane)
	{
		core::vector3df planeIntersectionPoint =
			(colData->m_unk_3C - trianglePlane.Normal)
			+ (colData->m_unk_24 * t0);

		if (triangle.isPointInsideFast(planeIntersectionPoint))
		{
			foundCollision = true;
			t = t0;
			collisionPoint = planeIntersectionPoint;
		}
	}

	// if we havent found a collision already we will have to sweep
	// the sphere against points and edges of the triangle. Note: A
	// collision inside the triangle will always happen before a
	// vertex or edge collision.

	if (!foundCollision)
	{
		core::vector3df velocity = colData->m_unk_24;
		core::vector3df base = colData->m_unk_3C;

		float velocitySqaredLength = velocity.getLengthSQ();
		float a,b,c;
		float newT;

		// for each edge or vertex a quadratic equation has to be solved:
		// a*t^2 + b*t + c = 0. We calculate a,b, and c for each test.

		// check against points
		a = velocitySqaredLength;

		// p1
		b = 2.0f * (velocity.dotProduct(base - triangle.pointA));
		c = (triangle.pointA-base).getLengthSQ() - 1.f;
		if (getLowestRoot(a,b,c,t, &newT))
		{
			t = newT;
			foundCollision = true;
			collisionPoint = triangle.pointA;
		}

		// p2
		if (!foundCollision)
		{
			b = 2.0f * (velocity.dotProduct(base - triangle.pointB));
			c = (triangle.pointB-base).getLengthSQ() - 1.f;
			if (getLowestRoot(a,b,c,t, &newT))
			{
				t = newT;
				foundCollision = true;
				collisionPoint = triangle.pointB;
			}
		}

		// p3
		if (!foundCollision)
		{
			b = 2.0f * (velocity.dotProduct(base - triangle.pointC));
			c = (triangle.pointC-base).getLengthSQ() - 1.f;
			if (getLowestRoot(a,b,c,t, &newT))
			{
				t = newT;
				foundCollision = true;
				collisionPoint = triangle.pointC;
			}
		}

		// check against edges:

		// p1 --- p2
		core::vector3df edge = triangle.pointB - triangle.pointA;
		core::vector3df baseToVertex = triangle.pointA - base;
		float edgeSqaredLength = edge.getLengthSQ();
		float edgeDotVelocity = edge.dotProduct(velocity);
		float edgeDotBaseToVertex = edge.dotProduct(baseToVertex);

		// calculate parameters for equation
		a = edgeSqaredLength* -velocitySqaredLength +
			edgeDotVelocity*edgeDotVelocity;
		b = edgeSqaredLength* (2.f *velocity.dotProduct(baseToVertex)) -
			2.0f*edgeDotVelocity*edgeDotBaseToVertex;
		c = edgeSqaredLength* (1.f -baseToVertex.getLengthSQ()) +
			edgeDotBaseToVertex*edgeDotBaseToVertex;

		// does the swept sphere collide against infinite edge?
		if (getLowestRoot(a,b,c,t,&newT))
		{
			float f = (edgeDotVelocity*newT - edgeDotBaseToVertex) / edgeSqaredLength;
			if (f >=0.0f && f <= 1.0f)
			{
				// intersection took place within segment
				t = newT;
				foundCollision = true;
				collisionPoint = triangle.pointA + (edge*f);
			}
		}

		// p2 --- p3
		edge = triangle.pointC-triangle.pointB;
		baseToVertex = triangle.pointB - base;
		edgeSqaredLength = edge.getLengthSQ();
		edgeDotVelocity = edge.dotProduct(velocity);
		edgeDotBaseToVertex = edge.dotProduct(baseToVertex);

		// calculate parameters for equation
		a = edgeSqaredLength* -velocitySqaredLength +
			edgeDotVelocity*edgeDotVelocity;
		b = edgeSqaredLength* (2*velocity.dotProduct(baseToVertex)) -
			2.0f*edgeDotVelocity*edgeDotBaseToVertex;
		c = edgeSqaredLength* (1-baseToVertex.getLengthSQ()) +
			edgeDotBaseToVertex*edgeDotBaseToVertex;

		// does the swept sphere collide against infinite edge?
		if (getLowestRoot(a,b,c,t,&newT))
		{
			float f = (edgeDotVelocity*newT-edgeDotBaseToVertex) /
				edgeSqaredLength;
			if (f >=0.0f && f <= 1.0f)
			{
				// intersection took place within segment
				t = newT;
				foundCollision = true;
				collisionPoint = triangle.pointB + (edge*f);
			}
		}


		// p3 --- p1
		edge = triangle.pointA-triangle.pointC;
		baseToVertex = triangle.pointC - base;
		edgeSqaredLength = edge.getLengthSQ();
		edgeDotVelocity = edge.dotProduct(velocity);
		edgeDotBaseToVertex = edge.dotProduct(baseToVertex);

		// calculate parameters for equation
		a = edgeSqaredLength* -velocitySqaredLength +
			edgeDotVelocity*edgeDotVelocity;
		b = edgeSqaredLength* (2*velocity.dotProduct(baseToVertex)) -
			2.0f*edgeDotVelocity*edgeDotBaseToVertex;
		c = edgeSqaredLength* (1-baseToVertex.getLengthSQ()) +
			edgeDotBaseToVertex*edgeDotBaseToVertex;

		// does the swept sphere collide against infinite edge?
		if (getLowestRoot(a,b,c,t,&newT))
		{
			float f = (edgeDotVelocity*newT-edgeDotBaseToVertex) /
				edgeSqaredLength;
			if (f >=0.0f && f <= 1.0f)
			{
				// intersection took place within segment
				t = newT;
				foundCollision = true;
				collisionPoint = triangle.pointC + (edge*f);
			}
		}
	}// end no collision found

	// set result:
	if (foundCollision)
	{
		// distance to collision is t
		float distToCollision = t*colData->m_unk_24.getLength();

		// does this triangle qualify for closest hit?
		if (!colData->m_unk_48 ||
			distToCollision	< colData->m_unk_4C)
		{
			colData->m_unk_4C = distToCollision;
			colData->m_unk_50 = collisionPoint;
			colData->m_unk_48 = true;
			colData->m_unk_5C = triangle;
			++colData->m_unk_80;
		}

	}// end found collision
}

glitch::scene::ISceneNode *CSceneCollisionManager::getSceneNodeFromRayBB(glitch::core::line3df ray, int idBitMask, bool bNoDebugObjects, glitch::scene::ISceneNode *root)
{
	ISceneNode* best = 0;
	float dist = FLT_MAX;

	if (!root)
		root = m_sceneManager->m_name;

	getPickedNodeBB(root, ray, idBitMask, bNoDebugObjects, dist, best);

	return best;
}

void CSceneCollisionManager::getPickedNodeBB(glitch::scene::ISceneNode *root, const glitch::core::line3df &ray, int bits, bool bNoDebugObjects, float &outbestdistance, glitch::scene::ISceneNode *&outbestnode)
{
	core::vector3df edges[8];

	ISceneNode::ChildList& children = root->m_children;

	for (ISceneNode::ChildList::iterator it = children.begin(); it != children.end(); ++it)
	{
		ISceneNode* current = &*it;

		if ((current->m_unk_108 & 1) &&
			(bNoDebugObjects ? !current->isDebugObject() : true) &&
			(bits==0 || (bits != 0 && (current->getID() & bits))))
		{
			// get world to object space transform
			core::matrix4 mat;
			if (!current->getAbsoluteTransformation().getInverse(mat))
				continue;

			// transform vector from world space to object space
			core::line3df line(ray);
			mat.transformVect(line.start);
			mat.transformVect(line.end);

			const core::aabbox3df& box = current->getBoundingBox();

			// do intersection test in object space
			float hitNear;
			float hitFar;
			if (box.intersectsWithSegment(line, hitNear, hitFar))
			{
				box.getEdges(edges);
				float distance = 0.0f;

				for (int e=0; e<8; ++e)
				{
					float t = edges[e].getDistanceFromSQ(line.start);
					if (t > distance)
						distance = t;
				}

				if (distance < outbestdistance)
				{
					outbestnode = current;
					outbestdistance = distance;
				}
			}
		}

		if ((current->m_unk_108 & 1))
			getPickedNodeBB(current, ray, bits, bNoDebugObjects, outbestdistance, outbestnode);
	}
}

glitch::scene::ISceneNode *CSceneCollisionManager::getSceneNodeFromCameraBB(glitch::scene::ICameraSceneNode *camera, int idBitMask, bool bNoDebugObjects)
{
	if (!camera)
		return 0;

	core::vector3df start = camera->getAbsolutePosition();
	core::vector3df end = camera->getTarget();

	end = start + ((end - start).normalize() * camera->getFarValue());
	core::line3d<float> line(start, end);

	return getSceneNodeFromRayBB(line, idBitMask, bNoDebugObjects, 0);
}

static inline core::vector3df getLowerCorner(const core::line3df& line)
{
	return core::vector3df(
		!(line.end.X < line.start.X) ? line.start.X : line.end.X,
		!(line.end.Y < line.start.Y) ? line.start.Y : line.end.Y,
		!(line.end.Z < line.start.Z) ? line.start.Z : line.end.Z);
}

static inline core::vector3df getUpperCorner(const core::line3df& line)
{
	return core::vector3df(
		!(line.start.X < line.end.X) ? line.start.X : line.end.X,
		!(line.start.Y < line.end.Y) ? line.start.Y : line.end.Y,
		!(line.start.Z < line.end.Z) ? line.start.Z : line.end.Z);
}

bool CSceneCollisionManager::getCollisionPoint(const glitch::core::line3df &ray, glitch::scene::ITriangleSelector *selector, glitch::core::vector3df &outIntersection, glitch::core::triangle3df &outTriangle)
{
	if (!selector)
	{
				return false;
	}

	int totalcnt = selector->getTriangleCount();
	if (totalcnt > (int)m_unk_10.size())
		m_unk_10.resize(totalcnt);

	const core::aabbox3df box(getLowerCorner(ray), getUpperCorner(ray));

	int cnt = 0;
	selector->getTriangles((&m_unk_10[0]), totalcnt, cnt, box, 0);

	const core::vector3df linevect = ray.getVector().normalize();
	core::vector3df intersection;
	float nearest = FLT_MAX;
	bool found = false;
	const float raylength = ray.getLengthSQ();

	const float minX = core::min_(ray.start.X, ray.end.X);
	const float maxX = core::max_(ray.start.X, ray.end.X);
	const float minY = core::min_(ray.start.Y, ray.end.Y);
	const float maxY = core::max_(ray.start.Y, ray.end.Y);
	const float minZ = core::min_(ray.start.Z, ray.end.Z);
	const float maxZ = core::max_(ray.start.Z, ray.end.Z);

	for (int i=0; i<cnt; ++i)
	{
		const core::triangle3df & triangle = m_unk_10[i];

		if(minX > triangle.pointA.X && minX > triangle.pointB.X && minX > triangle.pointC.X)
			continue;
		if(maxX < triangle.pointA.X && maxX < triangle.pointB.X && maxX < triangle.pointC.X)
			continue;
		if(minY > triangle.pointA.Y && minY > triangle.pointB.Y && minY > triangle.pointC.Y)
			continue;
		if(maxY < triangle.pointA.Y && maxY < triangle.pointB.Y && maxY < triangle.pointC.Y)
			continue;
		if(minZ > triangle.pointA.Z && minZ > triangle.pointB.Z && minZ > triangle.pointC.Z)
			continue;
		if(maxZ < triangle.pointA.Z && maxZ < triangle.pointB.Z && maxZ < triangle.pointC.Z)
			continue;

		if(ray.start.getDistanceFromSQ(triangle.pointA) >= nearest &&
			ray.start.getDistanceFromSQ(triangle.pointB) >= nearest &&
			ray.start.getDistanceFromSQ(triangle.pointC) >= nearest)
			continue;

		if (triangle.getIntersectionWithLine(ray.start, linevect, intersection))
		{
			const float tmp = intersection.getDistanceFromSQ(ray.start);
			const float tmp2 = intersection.getDistanceFromSQ(ray.end);

			if (tmp < raylength && tmp2 < raylength && tmp < nearest)
			{
				nearest = tmp;
				outTriangle = triangle;
				outIntersection = intersection;
				found = true;
			}
		}
	}

		return found;
}

CSceneCollisionManager::~CSceneCollisionManager()
{
	if (m_videoDriver)
		m_videoDriver->drop();
}

glitch::scene::ISceneNode *CSceneCollisionManager::getSceneNodeFromScreenCoordinatesBB(glitch::core::position2d<int> pos, int idBitMask, bool bNoDebugObjects)
{
	core::line3d<float> ln = getRayFromScreenCoordinates(pos, 0);

	if ( ln.start == ln.end )
		return 0;

	return getSceneNodeFromRayBB(ln, idBitMask, bNoDebugObjects, 0);
}

}}
