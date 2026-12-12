cmake_minimum_required(VERSION 4.0.0)

project(autobossfight_rematched)

add_library(autobossfight_entity_manager)

target_sources(autobossfight_entity_manager
	PRIVATE
		init_entities.c
		entity.c
		entity_ai.c
		player.c
		boss.c
		disp.c
)

target_include_directories(autobossfight_entity_manager
	PUBLIC	.
)
