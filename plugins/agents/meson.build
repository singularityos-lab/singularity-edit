if get_option('legacy_vala')
  edit_agents_plugin = shared_module('edit-agents',
    files('../../legacy/plugins/agents/agents_plugin.vala', '../../legacy/plugins/agents/acp_client.vala', '../../legacy/plugins/agents/agent_catalog.vala', '../../legacy/plugins/agents/agent_keys.vala', '../../legacy/plugins/agents/agent_session.vala', '../../legacy/plugins/agents/autopilot.vala', '../../legacy/plugins/agents/agent_panel.vala', '../../legacy/plugins/agents/agent_markdown.vala', '../../legacy/plugins/agents/mcp_server.vala'),
    dependencies: [edit_lib_dep, gee_dep, json_dep, dependency('libpeas-2'), dependency('libsoup-3.0'), dependency('libsecret-1'), meson.get_compiler('vala').find_library('posix')],
    install: true,
    install_dir: edit_plugin_dir / 'agents',
  )
endif
install_data('agents.plugin', install_dir: edit_plugin_dir / 'agents')
install_data('singularity-agents-symbolic.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'actions')
if get_option('legacy_vala')
  executable('singularity-edit-mcp', files('../../legacy/plugins/agents/mcp_bridge.vala'),
    dependencies: [dependency('gio-2.0'), dependency('gio-unix-2.0')],
    install: true,
    install_dir: get_option('libexecdir'),
  )
endif
