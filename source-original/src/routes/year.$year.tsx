import { createFileRoute, Outlet } from "@tanstack/react-router";

export const Route = createFileRoute("/year/$year")({
  component: () => <Outlet />,
});
