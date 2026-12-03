#pragma once

#include <memory>

#include <Utils.h>
#include <Graphic.h>
#include <Vector3D.h>

class CSprite
{
public:
	enum PlayState
	{
		PS_STOP,
		PS_CYCLE,
		PS_CYCLE_TERMINAL,
		PS_ONCE_DISAPPEAR,
		PS_ONCE_STOP,
	};

	enum ReadMode
	{
		RM_HORIZONTAL,
		RM_ONE_ROW,
		RM_ONE_COL,
	};

	enum Direction
	{
		D_DOWN,
		D_RIGHT,
		D_UP,
		D_LEFT,
	};

/* 图像 */
GET_SET_FUN_DECLAR(shared_ptr<Image>, m_img, Img)
GET_SET_FUN_DECLAR(int, m_row_num, RowNum)
GET_SET_FUN_DECLAR(int, m_col_num, ColNum)

/* 图像变换 */
GET_SET_FUN_DECLAR(CVector3D, m_center, Center)
GET_SET_FUN_DECLAR(CVector3D, m_position, Position)
GET_SET_FUN_DECLAR(CVector3D, m_rotation, Rotation)
GET_SET_FUN_DECLAR(CVector3D, m_scale, Scale)
GET_SET_FUN_DECLAR(Direction, m_direction, Direction)

/* 帧 */
GET_SET_FUN_DECLAR(float, m_frame_width, FrameWidth)
GET_SET_FUN_DECLAR(float, m_frame_height, FrameHeight)
GET_SET_FUN_DECLAR(int, m_frame_count, FrameCount)

/* 读取帧 */
GET_SET_FUN_DECLAR(ReadMode, m_read_mode, ReadMode)
GET_SET_FUN_DECLAR(PlayState, m_play_state, PlayState)
GET_SET_FUN_DECLAR(bool, m_is_visible, IsVisible)
GET_SET_FUN_DECLAR(int, m_cur_frame, CurFrame)
GET_SET_FUN_DECLAR(int, m_play_row, PlayRow)
GET_SET_FUN_DECLAR(int, m_play_col, PlayCol)
GET_SET_FUN_DECLAR(float, m_frame_terminal, FrameTerminal)
GET_SET_FUN_DECLAR(float, m_cycle_terminal, CycleTerminal)
GET_SET_FUN_DECLAR(float, m_waited_time, WaitedTime)

public:
	CSprite();
	CSprite(shared_ptr<Image> img, int row_num, int col_num, CVector3D center, CVector3D position, CVector3D rotation, CVector3D scale, Direction direction, ReadMode read_mode, int play_row, int play_col, float frame_terminal, float cycle_terminal);

	void Update(const float delta_time);

	void Draw();
};
